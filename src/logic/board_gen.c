// src/logic/board_gen.c — Board generation implementation
#include "logic/board_gen.h"

#include "core/slugs.h"
#include "core/components.h"
#include "logic/items.h"

#include <stdio.h>
#include <string.h>

// Create a minimal card with type and value
static GameCard makeCard(CardType type, int value, const char *slug) {
  GameCard card;
  memset(&card, 0, sizeof(card));
  card.cardType = type;
  card.value = value;
  if (slug != NULL) {
    snprintf(card.slug, sizeof(card.slug), "%s", slug);
  }
  return card;
}

int weightedPickIndex(const int *weights, int count, Rng *rng) {
  int total = 0;
  for (int i = 0; i < count; ++i) {
    total += weights[i];
  }
  int roll = rngRange(rng, 0, total - 1);
  int cumulative = 0;
  for (int i = 0; i < count; ++i) {
    cumulative += weights[i];
    if (roll < cumulative) {
      return i;
    }
  }
  return count - 1;
}

// Pick a random card type based on level rates (excluding monsters for first row)
static CardType pickCardType(const LevelConfig *config, Rng *rng, bool excludeMonsters) {
  CardType types[5];
  int weights[5];
  int count = 0;
  if (!excludeMonsters) {
    types[count] = CARD_TYPE_MONSTER;
    weights[count] = config->monsterRate;
    count++;
  }
  types[count] = CARD_TYPE_SHIELD;
  weights[count] = config->shieldRate;
  count++;
  types[count] = CARD_TYPE_HEAL;
  weights[count] = config->healRate;
  count++;
  types[count] = CARD_TYPE_GOLD;
  weights[count] = config->goldRate;
  count++;
  types[count] = CARD_TYPE_ITEM;
  weights[count] = config->itemRate;
  count++;

  return types[weightedPickIndex(weights, count, rng)];
}

// Pick a random value for a card type
static int pickCardValue(CardType type, const LevelConfig *config, Rng *rng) {
  if (type == CARD_TYPE_MONSTER) {
    if (config->monsterValues.count == 0) {
      return 0;
    }
    return config->monsterValues.items[rngRange(rng, 0, config->monsterValues.count - 1)];
  }
  // Shield, Heal, Gold: random 1-9
  return rngRange(rng, 1, 9);
}

GeneratedBoard
generateBoard(const LevelConfig *config, int level, const SlugArray *availableBiomes, Rng *rng) {
  GeneratedBoard result;
  memset(&result, 0, sizeof(result));
  boardInit(&result.slots);

  int totalRows = config->rows;

  // Step 0: Create empty board (rows x 3)
  boardResize(&result.slots, totalRows, 3);

  // Step 1: Place chests in rows 0..totalRows-4 (avoids last 3 rows)
  int chestCount = 1 + (level - 1) / 2;
  for (int i = 0; i < chestCount; ++i) {
    int chestRowMax = totalRows - 4;
    if (chestRowMax < 0) {
      chestRowMax = 0;
    }
    int row = rngRange(rng, 0, chestRowMax);
    int slot = rngRange(rng, 0, 2);
    int chestWeights[2] = {80, 20};
    int chestChoice = weightedPickIndex(chestWeights, 2, rng);
    const char *slug = (chestChoice == 0) ? SLUG_CHEST : SLUG_GOLDEN_CHEST;
    CardSlot cs;
    memset(&cs, 0, sizeof(cs));
    cs.card = makeCard(CARD_TYPE_PLACE, 0, slug);
    *boardGet(&result.slots, row, slot) = cs;
  }

  // Step 2: Place items in rows 0..totalRows-3 (avoids last 2 rows)
  int itemCount = 1 + (level - 1) / 2;
  for (int i = 0; i < itemCount; ++i) {
    int itemRowMax = totalRows - 3;
    if (itemRowMax < 0) {
      itemRowMax = 0;
    }
    int row = rngRange(rng, 0, itemRowMax);
    int slot = rngRange(rng, 0, 2);
    CardSlot cs;
    memset(&cs, 0, sizeof(cs));
    cs.card = makeCard(CARD_TYPE_ITEM, 0, SLUG_ITEM);
    *boardGet(&result.slots, row, slot) = cs;
  }

  // Step 3: Fill first row (row 0) — no monsters
  for (int col = 0; col < 3; ++col) {
    CardType ct = boardGet(&result.slots, 0, col)->card.cardType;
    if (ct == CARD_TYPE_PLACE || ct == CARD_TYPE_ITEM) {
      continue; // already placed by chest/item step
    }
    CardType type = pickCardType(config, rng, true);
    int value = pickCardValue(type, config, rng);
    CardSlot cs;
    memset(&cs, 0, sizeof(cs));
    cs.card = makeCard(type, value, NULL);
    *boardGet(&result.slots, 0, col) = cs;
  }

  // Step 4: Fill last row — biome cards or end card on level 6
  result.hasEndCard = (level == 6);

  if (level == 6) {
    CardSlot cs;
    memset(&cs, 0, sizeof(cs));
    cs.card = makeCard(CARD_TYPE_END_CARD, 0, SLUG_END);
    *boardGet(&result.slots, totalRows - 1, 1) = cs;
  } else {
    if (availableBiomes->count > 0) {
      snprintf(result.biome, sizeof(result.biome), "%s", availableBiomes->items[0].data);
    }
    int biomeCount = availableBiomes->count;
    if (biomeCount > 3) {
      biomeCount = 3;
    }
    if (biomeCount == 0) {
      // No biomes available — leave last row empty
    } else if (biomeCount == 1) {
      CardSlot cs;
      memset(&cs, 0, sizeof(cs));
      cs.card = makeCard(CARD_TYPE_BIOME, 0, availableBiomes->items[0].data);
      *boardGet(&result.slots, totalRows - 1, 1) = cs;
    } else if (biomeCount == 2) {
      CardSlot cs0;
      memset(&cs0, 0, sizeof(cs0));
      cs0.card = makeCard(CARD_TYPE_BIOME, 0, availableBiomes->items[0].data);
      *boardGet(&result.slots, totalRows - 1, 0) = cs0;
      CardSlot cs2;
      memset(&cs2, 0, sizeof(cs2));
      cs2.card = makeCard(CARD_TYPE_BIOME, 0, availableBiomes->items[1].data);
      *boardGet(&result.slots, totalRows - 1, 2) = cs2;
    } else {
      CardSlot cs0;
      memset(&cs0, 0, sizeof(cs0));
      cs0.card = makeCard(CARD_TYPE_BIOME, 0, availableBiomes->items[0].data);
      *boardGet(&result.slots, totalRows - 1, 0) = cs0;
      CardSlot cs1;
      memset(&cs1, 0, sizeof(cs1));
      cs1.card = makeCard(CARD_TYPE_BIOME, 0, availableBiomes->items[1].data);
      *boardGet(&result.slots, totalRows - 1, 1) = cs1;
      CardSlot cs2;
      memset(&cs2, 0, sizeof(cs2));
      cs2.card = makeCard(CARD_TYPE_BIOME, 0, availableBiomes->items[2].data);
      *boardGet(&result.slots, totalRows - 1, 2) = cs2;
    }
  }

  // Step 5: Second-to-last row — BOSS monster in center slot
  int bossRow = totalRows - 2;
  if (config->monsterValues.count > 0) {
    int bossValue = config->monsterValues.items[config->monsterValues.count - 1];
    CardSlot cs;
    memset(&cs, 0, sizeof(cs));
    cs.card = makeCard(CARD_TYPE_MONSTER, bossValue, SLUG_BOSS);
    *boardGet(&result.slots, bossRow, 1) = cs;
  }

  // Step 6: Fill remaining normal rows with weighted random
  // Rows 1 to totalRows-3 (inclusive), skipping already-filled slots
  for (int row = 1; row <= totalRows - 3; ++row) {
    // Determine number of cards: 1, 2, or 3
    int cardCountRates[3] = {
      config->cardsPerRow[0], config->cardsPerRow[1], config->cardsPerRow[2]
    };
    int cardCount = weightedPickIndex(cardCountRates, 3, rng) + 1;

    // Pick positions for cards (only empty/default slots)
    int emptySlots[3];
    int emptyCount = 0;
    for (int col = 0; col < 3; ++col) {
      CardType ct = boardGet(&result.slots, row, col)->card.cardType;
      if (ct == CARD_TYPE_PLACE || ct == CARD_TYPE_ITEM) {
        continue; // don't overwrite chests/items
      }
      if (strcmp(boardGet(&result.slots, row, col)->card.slug, SLUG_BOSS) == 0) {
        continue; // don't overwrite boss
      }
      emptySlots[emptyCount++] = col;
    }

    // Shuffle and pick up to cardCount positions
    for (int i = emptyCount - 1; i > 0; --i) {
      int j = rngRange(rng, 0, i);
      int tmp = emptySlots[i];
      emptySlots[i] = emptySlots[j];
      emptySlots[j] = tmp;
    }

    int toPlace = cardCount;
    if (toPlace > emptyCount) {
      toPlace = emptyCount;
    }

    for (int i = 0; i < toPlace; ++i) {
      int col = emptySlots[i];
      CardType type = pickCardType(config, rng, false);
      int value = pickCardValue(type, config, rng);
      CardSlot cs;
      memset(&cs, 0, sizeof(cs));
      cs.card = makeCard(type, value, NULL);
      *boardGet(&result.slots, row, col) = cs;
    }
  }

  return result;
}

GameCard spawnLoot(const LevelConfig *config, const CardArray *items, Rng *rng) {
  int healRate = config->healRate;
  int shieldRate = config->shieldRate;
  int monsterRate = config->monsterRate;

  if (hasItem(items, SLUG_HORN)) {
    healRate += 20;
  }
  if (hasItem(items, SLUG_SCALES)) {
    shieldRate += 20;
  }
  if (hasItem(items, SLUG_FOSSIL)) {
    monsterRate += 10;
  }

  CardType types[4];
  int weights[4];
  types[0] = CARD_TYPE_MONSTER;
  weights[0] = monsterRate;
  types[1] = CARD_TYPE_SHIELD;
  weights[1] = shieldRate;
  types[2] = CARD_TYPE_HEAL;
  weights[2] = healRate;
  types[3] = CARD_TYPE_GOLD;
  weights[3] = config->goldRate;

  CardType type = types[weightedPickIndex(weights, 4, rng)];
  int value = pickCardValue(type, config, rng);
  return makeCard(type, value, NULL);
}

void generatedBoardFree(GeneratedBoard *board) {
  boardFree(&board->slots);
}