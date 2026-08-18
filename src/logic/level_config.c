// src/logic/level_config.c — Level configuration implementation
// Pure game logic layer: no raylib includes
#include "logic/level_config.h"

#include "core/slugs.h"
#include "core/components.h"

#include <string.h>

LevelConfig getLevelConfig(int level) {
  static const int rows[6] = {15, 15, 15, 15, 15, 15};
  static const int cardsPerRow[6][3] = {
    {10, 15, 75},
    {10, 15, 75},
    {15, 20, 65},
    {15, 20, 65},
    {15, 20, 65},
    {25, 25, 50},
  };
  static const int monsterRate[6] = {100, 107, 113, 113, 100, 107};
  static const int shieldRate[6] = {33, 31, 29, 29, 33, 31};
  static const int healRate[6] = {33, 31, 29, 29, 33, 31};
  static const int goldRate[6] = {33, 31, 29, 29, 33, 31};
  static const int itemRate[6] = {1, 1, 1, 1, 1, 1};
  static const int monsterValuesCount[6] = {9, 9, 9, 8, 10, 9};
  static const int monsterValues[6][13] = {
    {1, 2, 3, 4, 5, 6, 7, 8, 9},
    {1, 2, 3, 4, 5, 6, 7, 8, 9},
    {1, 2, 3, 4, 5, 6, 7, 8, 9},
    {9, 9, 9, 10, 10, 11, 11, 11},
    {3, 4, 5, 6, 7, 8, 9, 10, 11, 12},
    {5, 6, 7, 8, 9, 10, 11, 12, 13},
  };

  int idx = level - 1;
  if (idx < 0) {
    idx = 0;
  }
  if (idx > 5) {
    idx = 5;
  }

  LevelConfig cfg;
  memset(&cfg, 0, sizeof(cfg));
  cfg.rows = rows[idx];
  cfg.cardsPerRow[0] = cardsPerRow[idx][0];
  cfg.cardsPerRow[1] = cardsPerRow[idx][1];
  cfg.cardsPerRow[2] = cardsPerRow[idx][2];
  cfg.monsterRate = monsterRate[idx];
  cfg.shieldRate = shieldRate[idx];
  cfg.healRate = healRate[idx];
  cfg.goldRate = goldRate[idx];
  cfg.itemRate = itemRate[idx];
  intArrayInit(&cfg.monsterValues);
  for (int i = 0; i < monsterValuesCount[idx]; ++i) {
    intArrayPush(&cfg.monsterValues, monsterValues[idx][i]);
  }
  return cfg;
}

LevelConfig getChestConfig(const char *chestType, int level) {
  LevelConfig cfg;
  memset(&cfg, 0, sizeof(cfg));
  intArrayInit(&cfg.monsterValues);

  if (strcmp(chestType, SLUG_GOLDEN_CHEST) == 0) {
    cfg.rows = 3;
    cfg.cardsPerRow[0] = 5;
    cfg.cardsPerRow[1] = 10;
    cfg.cardsPerRow[2] = 85;
    cfg.monsterRate = 0;
    cfg.shieldRate = 15;
    cfg.healRate = 15;
    cfg.goldRate = 15;
    cfg.itemRate = 55;
    if (level == 5) {
      cfg.cardsPerRow[0] = 20;
      cfg.cardsPerRow[1] = 30;
      cfg.cardsPerRow[2] = 50;
    }
    return cfg;
  }

  // Regular chest (default)
  cfg.rows = 2;
  cfg.cardsPerRow[0] = 5;
  cfg.cardsPerRow[1] = 10;
  cfg.cardsPerRow[2] = 85;
  cfg.monsterRate = 0;
  cfg.shieldRate = 10;
  cfg.healRate = 10;
  cfg.goldRate = 10;
  cfg.itemRate = 70;
  if (level == 5) {
    cfg.cardsPerRow[0] = 20;
    cfg.cardsPerRow[1] = 30;
    cfg.cardsPerRow[2] = 50;
  }
  return cfg;
}

void getAvailableBiomes(int level, const SlugArray *visited, SlugArray *out) {
  static const char *biomesByLevel[3][4] = {
    {SLUG_FOREST, SLUG_CAVE, SLUG_ENCHANTED_LANDS, SLUG_DESERT},
    {SLUG_ABYSS, NULL, NULL, NULL},
    {SLUG_UNDERWORLD, NULL, NULL, NULL},
  };
  static const int biomeCountByLevel[3] = {4, 1, 1};

  slugArrayClear(out);

  if (level < 1 || level > 3) {
    return;
  }

  for (int i = 0; i < biomeCountByLevel[level - 1]; ++i) {
    const char *b = biomesByLevel[level - 1][i];
    if (!slugArrayContains(visited, b)) {
      slugArrayPush(out, b);
    }
  }
}

void levelConfigFree(LevelConfig *config) {
  intArrayFree(&config->monsterValues);
}