// src/screens/home_screen.c — Home screen implementation
#include "screens/home_screen.h"

#include "core/colors.h"
#include "core/components.h"
#include "core/constants.h"
#include "core/screen.h"
#include "core/sfx.h"
#include "core/types.h"
#include "data/game_data.h"
#include "input/input.h"
#include "logic/account.h"
#include "raylib.h"
#include "render/menu_draw.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HOME_START_BTN_W 196.0f
#define HOME_START_BTN_H 50.0f
#define HOME_CLICK_PAD 4.0f

typedef struct {
  Screen base;
  Account account;
  HeroArray heroes;
  int selectedIndex;
  Button startButton;
  HeroRegistry heroReg;
  float pulseTime;

  bool dragging;
  Vector2 dragOffset;
  Vector2 dragPosition;
  int dragSourceIndex;
  bool dropSlotHover;
} HomeScreenState;

static void handleClick(HomeScreenState *st, Vector2 mousePos);
static void handleDragStart(HomeScreenState *st, Vector2 mousePos);
static void handleDragMove(HomeScreenState *st, Vector2 mousePos);
static void handleDragEnd(HomeScreenState *st, Vector2 mousePos);

static void slugToDisplayName(const char *slug, char *out, size_t outSize) {
  int write = 0;
  bool capitalizeNext = true;
  for (const char *c = slug; *c != '\0' && write < (int)outSize - 1; ++c) {
    if (*c == '-') {
      out[write++] = ' ';
      capitalizeNext = true;
    } else if (capitalizeNext) {
      out[write++] = (char)toupper((unsigned char)*c);
      capitalizeNext = false;
    } else {
      out[write++] = *c;
    }
  }
  out[write] = '\0';
}

static void recalcLayout(HomeScreenState *st) {
  float dropY = MENU_BAR_H + 60.0f;
  float heroGridY = dropY + DROP_CARD_H + 16.0f;
  float btnX = (DESIGN_WIDTH - HOME_START_BTN_W) / 2.0f;
  float btnY = heroGridY + HERO_GRID_ROWS * (HOME_HERO_CARD_H + HERO_GRID_GAP) + 20.0f;
  st->startButton.bounds = (Rectangle){btnX, btnY, HOME_START_BTN_W, HOME_START_BTN_H};
}

static void buildHeroGrid(HomeScreenState *st) {
  heroArrayClear(&st->heroes);

  for (int i = 0; i < st->account.heroes.count; ++i) {
    const HeroSave *save = &st->account.heroes.items[i];

    GameHero hero;
    memset(&hero, 0, sizeof(hero));
    snprintf(hero.slug, sizeof(hero.slug), "%s", save->slug);

    HeroData heroData = heroRegistryGetHero(&st->heroReg, save->slug);
    if (heroData.name[0] != '\0') {
      snprintf(hero.name, sizeof(hero.name), "%s", heroData.name);
    } else {
      slugToDisplayName(save->slug, hero.name, sizeof(hero.name));
    }
    snprintf(hero.description, sizeof(hero.description), "%s", heroData.description);
    hero.lifeMax = save->lifeMax;
    hero.shield = save->shield;
    hero.cost = save->cost;
    hero.startingItems = save->bag;
    hero.spriteX = heroData.spriteX;
    hero.spriteY = heroData.spriteY;
    hero.locked = save->locked;

    heroArrayPush(&st->heroes, hero);
  }
}

static void homeScreenOnEnter(Screen *self) {
  HomeScreenState *st = (HomeScreenState *)self;

  accountFree(&st->account);
  char *json = readFile("save.json");
  if (json != NULL) {
    st->account = loadAccount(json);
    free(json);
  } else {
    st->account = createDefaultAccount();
  }

  heroRegistryFree(&st->heroReg);
  char *heroesJson = readFile("assets/data/heroes.json");
  if (heroesJson != NULL) {
    heroRegistryLoadFromJson(&st->heroReg, heroesJson);
    free(heroesJson);
  }

  st->selectedIndex = -1;
  st->pulseTime = 0.0f;
  st->dragging = false;
  st->dropSlotHover = false;

  buildHeroGrid(st);
  recalcLayout(st);
}

static void homeScreenOnExit(Screen *self) {
  (void)self;
}

static void homeScreenUpdate(Screen *self, float dt) {
  HomeScreenState *st = (HomeScreenState *)self;

  if (st->base.layout == NULL) {
    return;
  }

  st->pulseTime += dt;

  Vector2 mousePos = virtualMousePosition(st->base.layout);

  st->startButton.hovered = CheckCollisionPointRec(mousePos, st->startButton.bounds);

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
}

static void homeScreenDraw(Screen *self) {
  HomeScreenState *st = (HomeScreenState *)self;

  if (st->base.res == NULL) {
    return;
  }

  ClearBackground(COLOR_HOME_BG);

  drawMenuBar(st->base.res, (float)DESIGN_WIDTH, st->account.gold);
  drawHomeTitle(st->base.res, (float)DESIGN_WIDTH);

  float dropY = MENU_BAR_H + 60.0f;
  const GameHero *selectedHeroPtr =
    (st->selectedIndex >= 0) ? &st->heroes.items[st->selectedIndex] : NULL;
  drawDropCard(
    st->base.res, st->pulseTime, (float)DESIGN_WIDTH, dropY, selectedHeroPtr, st->dropSlotHover
  );

  float heroGridY = dropY + DROP_CARD_H + 16.0f;
  drawHeroGrid(
    st->base.res,
    &st->heroes,
    &st->account,
    (float)DESIGN_WIDTH,
    heroGridY,
    st->selectedIndex,
    st->dragSourceIndex
  );

  drawStartButton(st->base.res, &st->startButton);

  if (st->dragging && st->dragSourceIndex >= 0 && st->dragSourceIndex < st->heroes.count) {
    drawDraggedHero(st->base.res, &st->heroes.items[st->dragSourceIndex], st->dragPosition);
  }
}

static void handleClick(HomeScreenState *st, Vector2 mousePos) {
  if (CheckCollisionPointRec(mousePos, st->startButton.bounds)) {
    if (st->selectedIndex >= 0 && !st->heroes.items[st->selectedIndex].locked) {
      screenManagerSetSelectedHero(
        st->base.screenManager, SCREEN_ID_GAME, &st->heroes.items[st->selectedIndex]
      );
      screenManagerSwitchTo(st->base.screenManager, SCREEN_ID_GAME);
    }
    return;
  }

  float dropY = MENU_BAR_H + 60.0f;
  float heroGridY = dropY + DROP_CARD_H + 16.0f;

  float totalW = HERO_GRID_COLS * HOME_HERO_CARD_W + (HERO_GRID_COLS - 1) * HERO_GRID_GAP;
  float startX = (DESIGN_WIDTH - totalW) / 2.0f;

  for (int i = 0; i < HERO_GRID_ROWS * HERO_GRID_COLS; ++i) {
    if (i >= st->heroes.count) {
      break;
    }

    int col = i % HERO_GRID_COLS;
    int row = i / HERO_GRID_COLS;

    float cardX = startX + col * (HOME_HERO_CARD_W + HERO_GRID_GAP);
    float cardY = heroGridY + row * (HOME_HERO_CARD_H + HERO_GRID_GAP);

    Rectangle cardRect = (Rectangle){cardX, cardY, HOME_HERO_CARD_W, HOME_HERO_CARD_H};

    if (CheckCollisionPointRec(mousePos, cardRect)) {
      if (st->heroes.items[i].locked) {
        for (int s = 0; s < st->account.heroes.count; ++s) {
          if (strcmp(st->account.heroes.items[s].slug, st->heroes.items[i].slug) == 0) {
            if (unlockHero(&st->account.heroes.items[s], &st->account)) {
              st->heroes.items[i].locked = false;
              char *saveJson = saveAccount(&st->account);
              if (saveJson != NULL) {
                FILE *saveFile = fopen("save.json", "w");
                if (saveFile != NULL) {
                  fputs(saveJson, saveFile);
                  fclose(saveFile);
                }
                free(saveJson);
              }
            }
            break;
          }
        }
      } else {
        st->selectedIndex = i;
      }
      return;
    }
  }
}

static void handleDragStart(HomeScreenState *st, Vector2 mousePos) {
  if (CheckCollisionPointRec(mousePos, st->startButton.bounds)) {
    if (st->selectedIndex >= 0 && !st->heroes.items[st->selectedIndex].locked) {
      screenManagerSetSelectedHero(
        st->base.screenManager, SCREEN_ID_GAME, &st->heroes.items[st->selectedIndex]
      );
      screenManagerSwitchTo(st->base.screenManager, SCREEN_ID_GAME);
    }
    return;
  }

  float dropY = MENU_BAR_H + 60.0f;
  float heroGridY = dropY + DROP_CARD_H + 16.0f;

  float totalW = HERO_GRID_COLS * HOME_HERO_CARD_W + (HERO_GRID_COLS - 1) * HERO_GRID_GAP;
  float startX = (DESIGN_WIDTH - totalW) / 2.0f;

  for (int i = 0; i < HERO_GRID_ROWS * HERO_GRID_COLS; ++i) {
    if (i >= st->heroes.count) {
      break;
    }

    if (st->heroes.items[i].locked) {
      continue;
    }

    int col = i % HERO_GRID_COLS;
    int row = i / HERO_GRID_COLS;

    float cardX = startX + col * (HOME_HERO_CARD_W + HERO_GRID_GAP);
    float cardY = heroGridY + row * (HOME_HERO_CARD_H + HERO_GRID_GAP);

    Rectangle cardRect = (Rectangle){
      cardX - HOME_CLICK_PAD,
      cardY - HOME_CLICK_PAD,
      HOME_HERO_CARD_W + HOME_CLICK_PAD * 2,
      HOME_HERO_CARD_H + HOME_CLICK_PAD * 2
    };

    if (CheckCollisionPointRec(mousePos, cardRect)) {
      st->dragging = true;
      st->dragSourceIndex = i;
      st->dragOffset.x = mousePos.x - (cardX + HOME_HERO_CARD_W / 2.0f);
      st->dragOffset.y = mousePos.y - (cardY + HOME_HERO_CARD_H / 2.0f);
      st->dragPosition.x = mousePos.x - st->dragOffset.x;
      st->dragPosition.y = mousePos.y - st->dragOffset.y;
      st->dropSlotHover = false;

      DragState *ds = getDragState();
      ds->active = true;
      ds->offset = st->dragOffset;
      ds->position = st->dragPosition;
      ds->sourceIndex = st->dragSourceIndex;

      if (st->base.res != NULL) {
        playSfx(st->base.res, SFX_DEAL_CARD);
      }
      return;
    }
  }

  handleClick(st, mousePos);
}

static void handleDragMove(HomeScreenState *st, Vector2 mousePos) {
  st->dragPosition.x = mousePos.x - st->dragOffset.x;
  st->dragPosition.y = mousePos.y - st->dragOffset.y;

  float dropY = MENU_BAR_H + 60.0f;
  float dropX = (DESIGN_WIDTH - DROP_CARD_W) / 2.0f;
  Rectangle dropRect = (Rectangle){dropX, dropY, DROP_CARD_W, DROP_CARD_H};

  Vector2 heroCenter = {st->dragPosition.x, st->dragPosition.y};
  st->dropSlotHover = CheckCollisionPointRec(heroCenter, dropRect);

  DragState *ds = getDragState();
  ds->position = st->dragPosition;
}

static void handleDragEnd(HomeScreenState *st, Vector2 mousePos) {
  (void)mousePos;

  if (st->dropSlotHover && st->dragSourceIndex >= 0) {
    st->selectedIndex = st->dragSourceIndex;
    if (st->base.res != NULL) {
      playSfx(st->base.res, SFX_DEAL_CARD);
    }
    screenManagerSetSelectedHero(
      st->base.screenManager, SCREEN_ID_GAME, &st->heroes.items[st->dragSourceIndex]
    );
    screenManagerSwitchTo(st->base.screenManager, SCREEN_ID_GAME);
  }

  st->dragging = false;
  st->dragSourceIndex = -1;
  st->dropSlotHover = false;

  DragState *ds = getDragState();
  ds->active = false;
  ds->sourceIndex = -1;
}

Screen *homeScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm) {
  HomeScreenState *st = (HomeScreenState *)calloc(1, sizeof(HomeScreenState));
  if (st == NULL) {
    return NULL;
  }

  st->base.res = res;
  st->base.layout = layout;
  st->base.screenManager = sm;
  st->base.id = SCREEN_ID_HOME;
  st->base.onEnter = homeScreenOnEnter;
  st->base.onExit = homeScreenOnExit;
  st->base.update = homeScreenUpdate;
  st->base.draw = homeScreenDraw;
  st->base.setSelectedHero = NULL;

  accountInit(&st->account);
  heroArrayInit(&st->heroes);

  return (Screen *)st;
}