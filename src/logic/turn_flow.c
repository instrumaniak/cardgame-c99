// src/logic/turn_flow.c — Turn sequence orchestrator implementation
// Pure game logic layer: no raylib includes, no I/O
#include "logic/turn_flow.h"

#include "core/slugs.h"
#include "core/components.h"
#include "logic/board_gen.h"
#include "logic/card_effects.h"
#include "logic/combat.h"
#include "logic/items.h"
#include "logic/level_config.h"

#include <stdio.h>
#include <string.h>

static int imin(int a, int b) {
  return a < b ? a : b;
}

static int imax(int a, int b) {
  return a > b ? a : b;
}

CardEffect playCard(GameState *gameState, int row, int col, Rng *rng) {
  PlayerState *player = &gameState->player;
  Board *board = &gameState->board;

  CardEffect emptyEffect;
  memset(&emptyEffect, 0, sizeof(emptyEffect));
  emptyEffect.soundEffect = SFX_NONE;

  if (board->count == 0) {
    return emptyEffect;
  }
  if (row < 0 || row >= board->count) {
    return emptyEffect;
  }
  if (col < 0 || col >= board->rows[row].count) {
    return emptyEffect;
  }
  if (row != gameState->currentRow) {
    return emptyEffect;
  }
  int colDiff = col - gameState->currentCol;
  if (colDiff < -1 || colDiff > 1) {
    return emptyEffect;
  }

  CardSlot *slot = boardGet(board, row, col);
  if (slot->consumed) {
    return emptyEffect;
  }

  const GameCard *card = &slot->card;

  // Resolve card effect — handles Monster/Shield/Heal/Gold player mutation
  CardEffect effect = resolveCard(card, player, &player->inventory.items, rng);

  // Handle Item/Drop: add card to bag and check combos
  if (card->cardType == CARD_TYPE_ITEM || card->cardType == CARD_TYPE_DROP) {
    cardArrayPush(&player->inventory.items, *card);
    ComboResult combo = checkMonsterEggCombo(&player->inventory.items);
    if (combo.triggered) {
      cardArrayFree(&player->inventory.items);
      player->inventory.items = combo.newItems;
    } else {
      cardArrayFree(&combo.newItems);
    }
  }

  // Carrot: +1 HP when moving to a different position
  if (hasItem(&player->inventory.items, SLUG_CARROT) && col != gameState->currentCol) {
    player->health.current += 1;
  }

  // Cap HP at effective max, clamp life and shield to >= 0
  int maxHp = calcMaxHp(&player->inventory.items, player->health.max);
  player->health.current = imin(player->health.current, maxHp);
  player->health.current = imax(player->health.current, 0);
  player->shield.value = imax(player->shield.value, 0);

  // Update hero position
  gameState->currentRow = row;
  gameState->currentCol = col;

  // Mark slot consumed
  slot->consumed = true;

  // Set HeroDrop status — special types override below
  gameState->status = GAME_STATUS_HERO_DROP;

  // Handle special card types that end the turn immediately
  switch (card->cardType) {
  case CARD_TYPE_BIOME:
    gameState->currentLevel++;
    gameState->status = GAME_STATUS_NOT_READY;
    return effect;
  case CARD_TYPE_PLACE:
    gameState->inChest = true;
    snprintf(gameState->chestType, sizeof(gameState->chestType), "%s", card->slug);
    gameState->status = GAME_STATUS_NOT_READY;
    return effect;
  case CARD_TYPE_END_CARD:
    gameState->status = GAME_STATUS_WIN;
    gameState->goldEarned = player->gold.amount;
    return effect;
  default:
    break;
  }

  // Check for passive monster attack from the row below
  checkMonsterPlay(gameState, rng);

  return effect;
}

void checkMonsterPlay(GameState *gameState, Rng *rng) {
  PlayerState *player = &gameState->player;
  Board *board = &gameState->board;

  int nextRow = gameState->currentRow + 1;
  if (nextRow >= board->count) {
    nextTurn(gameState);
    return;
  }

  CardSlot *nextSlot = boardGet(board, nextRow, gameState->currentCol);
  if (nextSlot->consumed || nextSlot->card.cardType != CARD_TYPE_MONSTER) {
    nextTurn(gameState);
    return;
  }

  // Invisibility cloak: dodge passive attack when life is even
  if (checkInvisibilityCloak(&player->inventory.items, player->health.current)) {
    nextTurn(gameState);
    return;
  }

  // Passive monster attack — resolveMonster calls applyDamage + applyAthelas
  // Ring-of-courage is handled inside applyDamage (adds shield when lifeAfterDamage == 1)
  resolveMonster(&nextSlot->card, player, &player->inventory.items);

  gameState->status = GAME_STATUS_MONSTER_ATTACK;

  // Replace killed monster with loot
  LevelConfig levelConfig = getLevelConfig(gameState->currentLevel);
  GameCard loot = spawnLoot(&levelConfig, &player->inventory.items, rng);
  nextSlot->card = loot;
  levelConfigFree(&levelConfig);

  nextTurn(gameState);
}

void nextTurn(GameState *gameState) {
  PlayerState *player = &gameState->player;

  // Death check — defensive safety-net. In practice, resolveMonster already
  // calls applyAthelas which handles non-combat deaths. This catches any
  // edge case where health reaches 0 through an unanticipated path.
  if (player->health.current <= 0) {
    if (hasItem(&player->inventory.items, SLUG_ATHELAS)) {
      player->health.current = 1;
      removeFirstItem(&player->inventory.items, SLUG_ATHELAS);
    } else {
      die(gameState);
      return;
    }
  }

  // Advance to next row and set Ready
  if (gameState->currentRow + 1 >= gameState->board.count) {
    die(gameState);
    return;
  }
  gameState->currentRow++;
  gameState->status = GAME_STATUS_READY;
}

int die(GameState *gameState) {
  gameState->status = GAME_STATUS_LOSE;
  int reward = gameState->player.gold.amount / 2;
  gameState->goldEarned = reward;
  return reward;
}