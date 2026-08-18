// src/screens/game_screen.c — Game screen implementation
#include "screens/game_screen.h"

#include "anim/easing.h"
#include "core/components.h"
#include "core/constants.h"
#include "core/screen.h"
#include "core/sfx.h"
#include "core/types.h"
#include "data/game_data.h"
#include "input/input.h"
#include "logic/account.h"
#include "logic/board_gen.h"
#include "logic/combat.h"
#include "logic/level_config.h"
#include "logic/turn_flow.h"
#include "raylib.h"
#include "render/board_draw.h"
#include "render/card_draw.h"
#include "render/hero_draw.h"
#include "render/hero_panel.h"
#include "render/hud_draw.h"
#include "screens/lose_screen.h"
#include "screens/win_screen.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GAME_BOARD_X 280.0f
#define GAME_BOARD_Y 80.0f
#define GAME_CARD_GAP 8.0f
#define GAME_CLICK_PAD 4.0f
#define SNAP_DURATION 0.2f
#define DEATH_DURATION 0.55f
#define ATTACK_DURATION 0.96f
#define ATTACK_DELAY 0.75f

typedef struct {
  Screen base;
  GameState game;
  GameHero hero;
  Account account;
  Rng rng;
  float delayTimer;
  bool isDelaying;
  AllRegistries regs;

  bool dragging;
  Vector2 dragOffset;
  Vector2 dragPosition;
  int hoveredCol;
  bool hoverValid;

  bool snapping;
  Vector2 snapStart;
  Vector2 snapEnd;
  float snapTimer;

  bool cardDying;
  int dyingRow;
  int dyingCol;
  GameCard dyingCard;
  float deathTimer;

  bool monsterAttacking;
  int attackingRow;
  int attackingCol;
  GameCard attackingCard;
  float attackTimer;
} GameScreenState;

static void handleDragStart(GameScreenState *st, Vector2 mousePos);
static void handleDragMove(GameScreenState *st, Vector2 mousePos);
static void handleDragEnd(GameScreenState *st, Vector2 mousePos);
static void updateDelay(GameScreenState *st, float dt);
static void updateSnap(GameScreenState *st, float dt);
static void updateDeath(GameScreenState *st, float dt);
static void updateAttack(GameScreenState *st, float dt);
static int calculateScore(const GameScreenState *st);
static float heroBoardX(const GameScreenState *st);
static float heroBoardY(void);
static void generateGameBoard(GameScreenState *st);
static void initGameState(GameScreenState *st);

static void heroCopy(GameHero *dst, const GameHero *src) {
  *dst = *src;
  slugArrayInit(&dst->startingItems);
  for (int i = 0; i < src->startingItems.count; ++i) {
    slugArrayPush(&dst->startingItems, src->startingItems.items[i].data);
  }
}

static void gameScreenSetSelectedHero(Screen *self, const GameHero *hero) {
  GameScreenState *st = (GameScreenState *)self;
  slugArrayFree(&st->hero.startingItems);
  heroCopy(&st->hero, hero);
}

static void gameScreenOnEnter(Screen *self) {
  GameScreenState *st = (GameScreenState *)self;

  accountFree(&st->account);
  char *json = readFile("save.json");
  if (json != NULL) {
    st->account = loadAccount(json);
    free(json);
  } else {
    st->account = createDefaultAccount();
  }

  freeAllRegistries(&st->regs);
  st->regs = loadAllRegistries();

  st->delayTimer = 0.0f;
  st->isDelaying = false;
  st->dragging = false;
  st->snapping = false;
  st->cardDying = false;
  st->monsterAttacking = false;

  initGameState(st);
}

static void gameScreenOnExit(Screen *self) {
  (void)self;
}

static void initGameState(GameScreenState *st) {
  gameStateFree(&st->game);
  gameStateInit(&st->game);

  snprintf(st->game.player.heroSlug, sizeof(st->game.player.heroSlug), "%s", st->hero.slug);
  st->game.player.health.max = calcMaxHp(&st->game.player.inventory.items, st->hero.lifeMax);
  st->game.player.health.current = st->game.player.health.max;
  st->game.player.shield.value = st->hero.shield;
  st->game.player.gold.amount = 0;
  st->game.player.athelasUsed = false;

  for (int i = 0; i < st->hero.startingItems.count; ++i) {
    GameCard item = itemRegistryGetItem(&st->regs.items, st->hero.startingItems.items[i].data);
    cardArrayPush(&st->game.player.inventory.items, item);
  }

  st->game.currentLevel = 1;
  st->game.currentRow = 0;
  st->game.currentCol = 1;
  st->game.goldEarned = 0;
  st->game.inChest = false;
  st->game.chestRowsRemaining = 0;
  st->game.chestType[0] = '\0';

  st->game.status = GAME_STATUS_NOT_STARTED;
  generateGameBoard(st);
}

static void generateGameBoard(GameScreenState *st) {
  LevelConfig config;
  if (st->game.inChest) {
    config = getChestConfig(st->game.chestType, st->game.currentLevel);
  } else {
    config = getLevelConfig(st->game.currentLevel);
  }

  SlugArray biomes;
  getAvailableBiomes(st->game.currentLevel, &st->game.visitedBiomes, &biomes);

  GeneratedBoard result = generateBoard(&config, st->game.currentLevel, &biomes, &st->rng);
  levelConfigFree(&config);
  slugArrayFree(&biomes);

  boardFree(&st->game.board);
  st->game.board = result.slots;
  result.slots.rows = NULL;
  result.slots.count = 0;
  result.slots.capacity = 0;

  snprintf(st->game.currentBiome, sizeof(st->game.currentBiome), "%s", result.biome);
  st->game.currentRow = 0;
  st->game.currentCol = 1;

  enrichBoard(&st->game.board, &st->regs.cards, &st->regs.items);

  if (st->base.res != NULL) {
    playSfx(st->base.res, SFX_DEAL_CARD);
  }
  st->game.status = GAME_STATUS_READY;
}

static float heroBoardX(const GameScreenState *st) {
  return GAME_BOARD_X + st->game.currentCol * ((float)CARD_WIDTH + GAME_CARD_GAP);
}

static float heroBoardY(void) {
  return GAME_BOARD_Y;
}

static void gameScreenUpdate(Screen *self, float dt) {
  GameScreenState *st = (GameScreenState *)self;

  if (st->base.layout == NULL) {
    return;
  }

  visualEffectArrayRemoveDone(&st->game.effects);

  for (int i = 0; i < st->game.effects.count; ++i) {
    animStateUpdate(&st->game.effects.items[i].anim, dt);
  }

  if (st->isDelaying) {
    updateDelay(st, dt);
    if (st->cardDying) {
      updateDeath(st, dt);
    }
    if (st->monsterAttacking) {
      updateAttack(st, dt);
    }
    if (st->snapping) {
      updateSnap(st, dt);
    }
    return;
  }

  switch (st->game.status) {
  case GAME_STATUS_NOT_STARTED:
    generateGameBoard(st);
    break;

  case GAME_STATUS_NOT_READY:
    generateGameBoard(st);
    break;

  case GAME_STATUS_READY: {
    Vector2 mousePos = virtualMousePosition(st->base.layout);

    if (st->dragging) {
      handleDragMove(st, mousePos);
      if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        handleDragEnd(st, mousePos);
      }
    } else {
      if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        handleDragStart(st, mousePos);
      }
    }
    break;
  }

  case GAME_STATUS_HERO_DROP:
  case GAME_STATUS_MONSTER_ATTACK:
    break;

  case GAME_STATUS_WIN:
  case GAME_STATUS_LOSE: {
    if (st->game.status == GAME_STATUS_WIN) {
      if (st->base.res != NULL) {
        playSfx(st->base.res, SFX_WIN);
      }
      Screen *winScreen = screenManagerGetScreen(st->base.screenManager, SCREEN_ID_WIN);
      winScreenSetResult(
        winScreen, &st->hero, &st->account, st->game.goldEarned, calculateScore(st)
      );
      screenManagerSwitchTo(st->base.screenManager, SCREEN_ID_WIN);
    } else {
      if (st->base.res != NULL) {
        playSfx(st->base.res, SFX_LOSE);
      }
      Screen *loseScreen = screenManagerGetScreen(st->base.screenManager, SCREEN_ID_LOSE);
      loseScreenSetResult(
        loseScreen, &st->hero, &st->account, st->game.goldEarned, calculateScore(st)
      );
      screenManagerSwitchTo(st->base.screenManager, SCREEN_ID_LOSE);
    }
    break;
  }
  }
}

static void handleDragStart(GameScreenState *st, Vector2 mousePos) {
  if (st->game.status != GAME_STATUS_READY) {
    return;
  }

  float hx = heroBoardX(st);
  float hy = heroBoardY();
  float slotW = (float)CARD_WIDTH;
  float slotH = (float)CARD_HEIGHT;

  Rectangle heroRect = {
    hx - GAME_CLICK_PAD, hy - GAME_CLICK_PAD, slotW + GAME_CLICK_PAD * 2, slotH + GAME_CLICK_PAD * 2
  };

  if (CheckCollisionPointRec(mousePos, heroRect)) {
    st->dragging = true;
    st->dragOffset.x = mousePos.x - hx - slotW / 2.0f;
    st->dragOffset.y = mousePos.y - hy - slotH / 2.0f;
    st->dragPosition.x = mousePos.x - st->dragOffset.x;
    st->dragPosition.y = mousePos.y - st->dragOffset.y;
    st->hoveredCol = -1;
    st->hoverValid = false;

    DragState *drag = getDragState();
    drag->active = true;
    drag->offset = st->dragOffset;
    drag->position = st->dragPosition;
    drag->hoveredCol = -1;
    drag->hoverValid = false;

    if (st->base.res != NULL) {
      playSfx(st->base.res, SFX_DEAL_CARD);
    }
  }
}

static void handleDragMove(GameScreenState *st, Vector2 mousePos) {
  st->dragPosition.x = mousePos.x - st->dragOffset.x;
  st->dragPosition.y = mousePos.y - st->dragOffset.y;

  DragState *drag = getDragState();
  drag->position = st->dragPosition;

  float heroCenterX = st->dragPosition.x;
  float heroCenterY = st->dragPosition.y;

  st->hoveredCol = -1;
  st->hoverValid = false;

  float slotW = (float)CARD_WIDTH;
  float slotH = (float)CARD_HEIGHT;

  for (int col = 0; col < SLOTS_PER_ROW; ++col) {
    float cardX = GAME_BOARD_X + col * (slotW + GAME_CARD_GAP);
    float cardY = GAME_BOARD_Y;

    if (
      heroCenterX >= cardX && heroCenterX <= cardX + slotW && heroCenterY >= cardY &&
      heroCenterY <= cardY + slotH
    ) {
      st->hoveredCol = col;

      int row = st->game.currentRow;
      if (col < boardCols(&st->game.board, row)) {
        const CardSlot *slot = boardGet(&st->game.board, row, col);
        int colDist = abs(col - st->game.currentCol);
        st->hoverValid = !slot->consumed && colDist <= 1;
      }
      break;
    }
  }

  drag->hoveredCol = st->hoveredCol;
  drag->hoverValid = st->hoverValid;
}

static void handleDragEnd(GameScreenState *st, Vector2 mousePos) {
  (void)mousePos;
  DragState *drag = getDragState();

  if (st->hoverValid && st->hoveredCol >= 0) {
    int row = st->game.currentRow;
    int col = st->hoveredCol;

    const CardSlot *slot = boardGet(&st->game.board, row, col);
    st->dyingCard = slot->card;

    bool monsterBelow = false;
    if (row + 1 < boardRows(&st->game.board) && col < boardCols(&st->game.board, row + 1)) {
      const CardSlot *nextSlot = boardGet(&st->game.board, row + 1, col);
      monsterBelow = !nextSlot->consumed && nextSlot->card.cardType == CARD_TYPE_MONSTER;
      if (monsterBelow) {
        st->attackingCard = nextSlot->card;
      }
    }

    CardEffect effect = playCard(&st->game, row, col, &st->rng);
    if (effect.soundEffect != SFX_NONE && st->base.res != NULL) {
      playSfx(st->base.res, effect.soundEffect);
    }

    st->snapping = true;
    st->snapStart = st->dragPosition;
    st->snapEnd.x = heroBoardX(st) + (float)CARD_WIDTH / 2.0f;
    st->snapEnd.y = heroBoardY() + (float)CARD_HEIGHT / 2.0f;
    st->snapTimer = 0.0f;

    st->cardDying = true;
    st->dyingRow = row;
    st->dyingCol = col;
    st->deathTimer = 0.0f;

    if (monsterBelow) {
      st->monsterAttacking = true;
      st->attackingRow = row;
      st->attackingCol = col;
      st->attackTimer = 0.0f;
      st->isDelaying = true;
      st->delayTimer = DEATH_DURATION + ATTACK_DURATION;
    } else {
      st->isDelaying = true;
      st->delayTimer = DEATH_DURATION;
    }
  }

  st->dragging = false;
  st->hoveredCol = -1;
  st->hoverValid = false;

  drag->active = false;
  drag->hoveredCol = -1;
  drag->hoverValid = false;
}

static void updateDelay(GameScreenState *st, float dt) {
  st->delayTimer -= dt;
  if (st->delayTimer <= 0.0f) {
    st->isDelaying = false;
    st->cardDying = false;
    st->monsterAttacking = false;
  }
}

static void updateSnap(GameScreenState *st, float dt) {
  st->snapTimer += dt;
  float t = fminf(st->snapTimer / SNAP_DURATION, 1.0f);
  t = easeOut(t);

  st->dragPosition.x = lerp(st->snapStart.x, st->snapEnd.x, t);
  st->dragPosition.y = lerp(st->snapStart.y, st->snapEnd.y, t);

  DragState *drag = getDragState();
  drag->position = st->dragPosition;

  if (t >= 1.0f) {
    st->snapping = false;
    st->dragPosition = st->snapEnd;
    drag->position = st->snapEnd;
  }
}

static void updateDeath(GameScreenState *st, float dt) {
  st->deathTimer += dt;
}

static void updateAttack(GameScreenState *st, float dt) {
  st->attackTimer += dt;
}

static int calculateScore(const GameScreenState *st) {
  return st->game.goldEarned + st->game.currentLevel * 10;
}

static void gameScreenDraw(Screen *self) {
  GameScreenState *st = (GameScreenState *)self;

  if (st->base.res == NULL) {
    return;
  }

  ClearBackground(BLACK);

  drawBoard(
    st->base.res,
    &st->game.board,
    st->game.currentRow,
    GAME_BOARD_X,
    GAME_BOARD_Y,
    &st->game.player.inventory.items,
    st->hoveredCol,
    st->hoverValid
  );

  float hx = heroBoardX(st) + (float)CARD_WIDTH / 2.0f;
  float hy = heroBoardY() + (float)CARD_HEIGHT / 2.0f;
  bool isReady = (st->game.status == GAME_STATUS_READY && !st->dragging && !st->snapping);
  bool isDragging = st->dragging || st->snapping;

  if (isDragging) {
    hx = st->dragPosition.x;
    hy = st->dragPosition.y;
  }

  float heroScale = 1.0f;
  if (isDragging) {
    heroScale = HERO_DRAG_SCALE;
  }

  drawHeroOnBoard(st->base.res, &st->hero, hx, hy, heroScale, isReady, isDragging);

  if (st->cardDying && st->dyingRow >= 0 && st->dyingCol >= 0) {
    float deathT = fminf(st->deathTimer / DEATH_DURATION, 1.0f);
    float deathX = GAME_BOARD_X + st->dyingCol * ((float)CARD_WIDTH + GAME_CARD_GAP);
    float deathY = GAME_BOARD_Y;
    drawCard(
      st->base.res,
      &st->dyingCard,
      deathX,
      deathY,
      (float)CARD_WIDTH,
      (float)CARD_HEIGHT,
      true,
      1.0f - deathT
    );
  }

  if (st->monsterAttacking && st->attackingRow >= 0 && st->attackingCol >= 0) {
    float attackT = fminf(st->attackTimer / ATTACK_DURATION, 1.0f);
    float delayRatio = ATTACK_DELAY / ATTACK_DURATION;

    if (attackT > delayRatio) {
      float animT = (attackT - delayRatio) / (1.0f - delayRatio);
      animT = fminf(animT, 1.0f);

      float slotW = (float)CARD_WIDTH;
      float slotH = (float)CARD_HEIGHT;
      float monsterX = GAME_BOARD_X + st->attackingCol * (slotW + GAME_CARD_GAP);
      float monsterY = GAME_BOARD_Y + ROW_HEIGHT;

      float translateY = slotH * 0.85f * easeOut(animT);
      float scale = 1.0f + 0.2f * easeOut(animT);
      float alpha = 1.0f;
      if (animT > 0.5f) {
        alpha = 1.0f - (animT - 0.5f) / 0.5f;
      }

      float drawW = slotW * scale;
      float drawH = slotH * scale;
      float drawX = monsterX - (drawW - slotW) / 2.0f;
      float drawY = monsterY + translateY - (drawH - slotH) / 2.0f;

      drawCard(st->base.res, &st->attackingCard, drawX, drawY, drawW, drawH, true, alpha);
    }
  }

  drawHeroPanel(st->base.res, &st->game.player, &st->hero, 0.0f, 0.0f);
  drawHud(st->base.res, st->game.currentLevel, st->game.goldEarned, &st->game.effects);
}

Screen *gameScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm) {
  GameScreenState *st = (GameScreenState *)calloc(1, sizeof(GameScreenState));
  if (st == NULL) {
    return NULL;
  }

  st->base.res = res;
  st->base.layout = layout;
  st->base.screenManager = sm;
  st->base.id = SCREEN_ID_GAME;
  st->base.onEnter = gameScreenOnEnter;
  st->base.onExit = gameScreenOnExit;
  st->base.update = gameScreenUpdate;
  st->base.draw = gameScreenDraw;
  st->base.setSelectedHero = gameScreenSetSelectedHero;

  accountInit(&st->account);
  heroCopy(&st->hero, &(GameHero){0});
  st->rng.state = 5489u;

  return (Screen *)st;
}