// tests/test_level_config.c — Unit tests for level configuration
#include "core/components.h"
#include "core/slugs.h"
#include "logic/level_config.h"

#include <criterion/criterion.h>

#include <string.h>

static void requireMonsterValues(const IntArray *actual, const int *expected, int count) {
  cr_assert_eq(actual->count, count);
  for (int i = 0; i < count; ++i) {
    cr_assert_eq(actual->items[i], expected[i]);
  }
}

Test(level_config, level_1) {
  LevelConfig cfg = getLevelConfig(1);
  cr_assert_eq(cfg.rows, 15);
  cr_assert_eq(cfg.monsterRate, 100);
  cr_assert_eq(cfg.shieldRate, 33);
  cr_assert_eq(cfg.healRate, 33);
  cr_assert_eq(cfg.goldRate, 33);
  cr_assert_eq(cfg.itemRate, 1);
  cr_assert_eq(cfg.cardsPerRow[0], 10);
  cr_assert_eq(cfg.cardsPerRow[1], 15);
  cr_assert_eq(cfg.cardsPerRow[2], 75);
  {
    const int expected[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    requireMonsterValues(&cfg.monsterValues, expected, 9);
  }
  levelConfigFree(&cfg);
}

Test(level_config, level_2) {
  LevelConfig cfg = getLevelConfig(2);
  cr_assert_eq(cfg.rows, 15);
  cr_assert_eq(cfg.monsterRate, 107);
  cr_assert_eq(cfg.shieldRate, 31);
  cr_assert_eq(cfg.healRate, 31);
  cr_assert_eq(cfg.goldRate, 31);
  cr_assert_eq(cfg.itemRate, 1);
  cr_assert_eq(cfg.cardsPerRow[0], 10);
  cr_assert_eq(cfg.cardsPerRow[1], 15);
  cr_assert_eq(cfg.cardsPerRow[2], 75);
  {
    const int expected[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    requireMonsterValues(&cfg.monsterValues, expected, 9);
  }
  levelConfigFree(&cfg);
}

Test(level_config, level_3) {
  LevelConfig cfg = getLevelConfig(3);
  cr_assert_eq(cfg.rows, 15);
  cr_assert_eq(cfg.monsterRate, 113);
  cr_assert_eq(cfg.shieldRate, 29);
  cr_assert_eq(cfg.healRate, 29);
  cr_assert_eq(cfg.goldRate, 29);
  cr_assert_eq(cfg.itemRate, 1);
  cr_assert_eq(cfg.cardsPerRow[0], 15);
  cr_assert_eq(cfg.cardsPerRow[1], 20);
  cr_assert_eq(cfg.cardsPerRow[2], 65);
  {
    const int expected[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    requireMonsterValues(&cfg.monsterValues, expected, 9);
  }
  levelConfigFree(&cfg);
}

Test(level_config, level_4_weighted_monsters) {
  LevelConfig cfg = getLevelConfig(4);
  cr_assert_eq(cfg.rows, 15);
  cr_assert_eq(cfg.monsterRate, 113);
  cr_assert_eq(cfg.shieldRate, 29);
  cr_assert_eq(cfg.healRate, 29);
  cr_assert_eq(cfg.goldRate, 29);
  cr_assert_eq(cfg.itemRate, 1);
  cr_assert_eq(cfg.cardsPerRow[0], 15);
  cr_assert_eq(cfg.cardsPerRow[1], 20);
  cr_assert_eq(cfg.cardsPerRow[2], 65);
  {
    const int expected[] = {9, 9, 9, 10, 10, 11, 11, 11};
    requireMonsterValues(&cfg.monsterValues, expected, 8);
  }
  levelConfigFree(&cfg);
}

Test(level_config, level_5) {
  LevelConfig cfg = getLevelConfig(5);
  cr_assert_eq(cfg.rows, 15);
  cr_assert_eq(cfg.monsterRate, 100);
  cr_assert_eq(cfg.shieldRate, 33);
  cr_assert_eq(cfg.healRate, 33);
  cr_assert_eq(cfg.goldRate, 33);
  cr_assert_eq(cfg.itemRate, 1);
  cr_assert_eq(cfg.cardsPerRow[0], 15);
  cr_assert_eq(cfg.cardsPerRow[1], 20);
  cr_assert_eq(cfg.cardsPerRow[2], 65);
  {
    const int expected[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    requireMonsterValues(&cfg.monsterValues, expected, 10);
  }
  levelConfigFree(&cfg);
}

Test(level_config, level_6) {
  LevelConfig cfg = getLevelConfig(6);
  cr_assert_eq(cfg.rows, 15);
  cr_assert_eq(cfg.monsterRate, 107);
  cr_assert_eq(cfg.shieldRate, 31);
  cr_assert_eq(cfg.healRate, 31);
  cr_assert_eq(cfg.goldRate, 31);
  cr_assert_eq(cfg.itemRate, 1);
  cr_assert_eq(cfg.cardsPerRow[0], 25);
  cr_assert_eq(cfg.cardsPerRow[1], 25);
  cr_assert_eq(cfg.cardsPerRow[2], 50);
  {
    const int expected[] = {5, 6, 7, 8, 9, 10, 11, 12, 13};
    requireMonsterValues(&cfg.monsterValues, expected, 9);
  }
  levelConfigFree(&cfg);
}

Test(level_config, clamps_out_of_range) {
  LevelConfig cfg0 = getLevelConfig(0);
  cr_assert_eq(cfg0.monsterRate, 100);
  levelConfigFree(&cfg0);

  LevelConfig cfg7 = getLevelConfig(7);
  cr_assert_eq(cfg7.cardsPerRow[0], 25);
  levelConfigFree(&cfg7);
}

Test(level_config, chest_regular) {
  LevelConfig cfg = getChestConfig(SLUG_CHEST, 1);
  cr_assert_eq(cfg.rows, 2);
  cr_assert_eq(cfg.itemRate, 70);
  cr_assert_eq(cfg.shieldRate, 10);
  cr_assert_eq(cfg.healRate, 10);
  cr_assert_eq(cfg.goldRate, 10);
  cr_assert_eq(cfg.monsterRate, 0);
  cr_assert_eq(cfg.cardsPerRow[0], 5);
  cr_assert_eq(cfg.cardsPerRow[1], 10);
  cr_assert_eq(cfg.cardsPerRow[2], 85);
  levelConfigFree(&cfg);
}

Test(level_config, chest_golden) {
  LevelConfig cfg = getChestConfig(SLUG_GOLDEN_CHEST, 1);
  cr_assert_eq(cfg.rows, 3);
  cr_assert_eq(cfg.itemRate, 55);
  cr_assert_eq(cfg.shieldRate, 15);
  cr_assert_eq(cfg.healRate, 15);
  cr_assert_eq(cfg.goldRate, 15);
  cr_assert_eq(cfg.monsterRate, 0);
  cr_assert_eq(cfg.cardsPerRow[0], 5);
  cr_assert_eq(cfg.cardsPerRow[1], 10);
  cr_assert_eq(cfg.cardsPerRow[2], 85);
  levelConfigFree(&cfg);
}

Test(level_config, chest_level_5_wider_rows) {
  LevelConfig chest = getChestConfig(SLUG_CHEST, 5);
  cr_assert_eq(chest.cardsPerRow[0], 20);
  cr_assert_eq(chest.cardsPerRow[1], 30);
  cr_assert_eq(chest.cardsPerRow[2], 50);
  levelConfigFree(&chest);

  LevelConfig golden = getChestConfig(SLUG_GOLDEN_CHEST, 5);
  cr_assert_eq(golden.cardsPerRow[0], 20);
  cr_assert_eq(golden.cardsPerRow[1], 30);
  cr_assert_eq(golden.cardsPerRow[2], 50);
  levelConfigFree(&golden);
}

Test(level_config, biomes_level_1_no_visited) {
  SlugArray visited;
  slugArrayInit(&visited);
  SlugArray biomes;
  slugArrayInit(&biomes);
  getAvailableBiomes(1, &visited, &biomes);

  cr_assert_eq(biomes.count, 4);
  cr_assert_str_eq(biomes.items[0].data, SLUG_FOREST);
  cr_assert_str_eq(biomes.items[1].data, SLUG_CAVE);
  cr_assert_str_eq(biomes.items[2].data, SLUG_ENCHANTED_LANDS);
  cr_assert_str_eq(biomes.items[3].data, SLUG_DESERT);

  slugArrayFree(&visited);
  slugArrayFree(&biomes);
}

Test(level_config, biomes_level_1_one_visited) {
  SlugArray visited;
  slugArrayInit(&visited);
  slugArrayPush(&visited, SLUG_FOREST);
  SlugArray biomes;
  slugArrayInit(&biomes);
  getAvailableBiomes(1, &visited, &biomes);

  cr_assert_eq(biomes.count, 3);

  slugArrayFree(&visited);
  slugArrayFree(&biomes);
}

Test(level_config, biomes_level_1_all_visited) {
  SlugArray visited;
  slugArrayInit(&visited);
  slugArrayPush(&visited, SLUG_FOREST);
  slugArrayPush(&visited, SLUG_CAVE);
  slugArrayPush(&visited, SLUG_ENCHANTED_LANDS);
  slugArrayPush(&visited, SLUG_DESERT);
  SlugArray biomes;
  slugArrayInit(&biomes);
  getAvailableBiomes(1, &visited, &biomes);

  cr_assert_eq(biomes.count, 0);

  slugArrayFree(&visited);
  slugArrayFree(&biomes);
}

Test(level_config, biomes_level_2_no_visited) {
  SlugArray visited;
  slugArrayInit(&visited);
  SlugArray biomes;
  slugArrayInit(&biomes);
  getAvailableBiomes(2, &visited, &biomes);

  cr_assert_eq(biomes.count, 1);
  cr_assert_str_eq(biomes.items[0].data, SLUG_ABYSS);

  slugArrayFree(&visited);
  slugArrayFree(&biomes);
}

Test(level_config, biomes_level_2_all_visited) {
  SlugArray visited;
  slugArrayInit(&visited);
  slugArrayPush(&visited, SLUG_ABYSS);
  SlugArray biomes;
  slugArrayInit(&biomes);
  getAvailableBiomes(2, &visited, &biomes);

  cr_assert_eq(biomes.count, 0);

  slugArrayFree(&visited);
  slugArrayFree(&biomes);
}

Test(level_config, biomes_level_3_no_visited) {
  SlugArray visited;
  slugArrayInit(&visited);
  SlugArray biomes;
  slugArrayInit(&biomes);
  getAvailableBiomes(3, &visited, &biomes);

  cr_assert_eq(biomes.count, 1);
  cr_assert_str_eq(biomes.items[0].data, SLUG_UNDERWORLD);

  slugArrayFree(&visited);
  slugArrayFree(&biomes);
}

Test(level_config, biomes_level_3_all_visited) {
  SlugArray visited;
  slugArrayInit(&visited);
  slugArrayPush(&visited, SLUG_UNDERWORLD);
  SlugArray biomes;
  slugArrayInit(&biomes);
  getAvailableBiomes(3, &visited, &biomes);

  cr_assert_eq(biomes.count, 0);

  slugArrayFree(&visited);
  slugArrayFree(&biomes);
}

Test(level_config, biomes_out_of_range) {
  SlugArray visited;
  slugArrayInit(&visited);
  SlugArray biomes;
  slugArrayInit(&biomes);
  getAvailableBiomes(4, &visited, &biomes);

  cr_assert_eq(biomes.count, 0);

  slugArrayFree(&visited);
  slugArrayFree(&biomes);
}