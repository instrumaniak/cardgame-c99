// tests/test_board_gen.c — Unit tests for board generation
#include "core/components.h"
#include "core/slugs.h"
#include "core/types.h"
#include "logic/board_gen.h"
#include "logic/level_config.h"

#include <criterion/criterion.h>

#include <string.h>

static SlugArray makeBiomes(const char *a, const char *b) {
  SlugArray arr;
  slugArrayInit(&arr);
  if (a != NULL) {
    slugArrayPush(&arr, a);
  }
  if (b != NULL) {
    slugArrayPush(&arr, b);
  }
  return arr;
}

Test(board_gen, weighted_pick_proportional) {
  int weights[3] = {70, 20, 10};
  int counts[3] = {0, 0, 0};
  Rng rng;
  rng.state = 42;

  for (int i = 0; i < 10000; ++i) {
    counts[weightedPickIndex(weights, 3, &rng)]++;
  }

  cr_assert_gt(counts[0], 6000);
  cr_assert_gt(counts[1], 1500);
  cr_assert_lt(counts[1], 2500);
  cr_assert_gt(counts[2], 500);
  cr_assert_lt(counts[2], 1500);
}

Test(board_gen, correct_dimensions) {
  Rng rng;
  rng.state = 42;
  LevelConfig cfg = getLevelConfig(1);
  SlugArray biomes = makeBiomes(SLUG_FOREST, SLUG_CAVE);
  GeneratedBoard board = generateBoard(&cfg, 1, &biomes, &rng);

  cr_assert_eq(board.slots.count, 15);
  for (int row = 0; row < board.slots.count; ++row) {
    cr_assert_eq(board.slots.rows[row].count, 3);
  }

  generatedBoardFree(&board);
  levelConfigFree(&cfg);
  slugArrayFree(&biomes);
}

Test(board_gen, first_row_has_no_monsters) {
  Rng rng;
  rng.state = 42;
  LevelConfig cfg = getLevelConfig(1);
  SlugArray biomes = makeBiomes(SLUG_FOREST, SLUG_CAVE);
  GeneratedBoard board = generateBoard(&cfg, 1, &biomes, &rng);

  for (int col = 0; col < 3; ++col) {
    cr_assert_neq(boardGet(&board.slots, 0, col)->card.cardType, CARD_TYPE_MONSTER);
  }

  generatedBoardFree(&board);
  levelConfigFree(&cfg);
  slugArrayFree(&biomes);
}

Test(board_gen, last_row_biome_level_1) {
  Rng rng;
  rng.state = 42;
  LevelConfig cfg = getLevelConfig(1);
  SlugArray biomes = makeBiomes(SLUG_FOREST, SLUG_CAVE);
  GeneratedBoard board = generateBoard(&cfg, 1, &biomes, &rng);

  int biomeCount = 0;
  for (int col = 0; col < 3; ++col) {
    if (boardGet(&board.slots, 14, col)->card.cardType == CARD_TYPE_BIOME) {
      biomeCount++;
    }
  }
  cr_assert_geq(biomeCount, 1);
  cr_assert_eq(board.hasEndCard, false);

  generatedBoardFree(&board);
  levelConfigFree(&cfg);
  slugArrayFree(&biomes);
}

Test(board_gen, last_row_end_card_level_6) {
  Rng rng;
  rng.state = 42;
  LevelConfig cfg = getLevelConfig(6);
  SlugArray biomes = makeBiomes(NULL, NULL);
  GeneratedBoard board = generateBoard(&cfg, 6, &biomes, &rng);

  bool hasEnd = false;
  for (int col = 0; col < 3; ++col) {
    if (boardGet(&board.slots, 14, col)->card.cardType == CARD_TYPE_END_CARD) {
      hasEnd = true;
    }
  }
  cr_assert(hasEnd);
  cr_assert_eq(board.hasEndCard, true);

  generatedBoardFree(&board);
  levelConfigFree(&cfg);
  slugArrayFree(&biomes);
}

Test(board_gen, boss_center_second_to_last_row) {
  Rng rng;
  rng.state = 42;
  LevelConfig cfg = getLevelConfig(1);
  SlugArray biomes = makeBiomes(SLUG_FOREST, SLUG_CAVE);
  GeneratedBoard board = generateBoard(&cfg, 1, &biomes, &rng);

  cr_assert_eq(boardGet(&board.slots, 13, 1)->card.cardType, CARD_TYPE_MONSTER);
  cr_assert_eq(boardGet(&board.slots, 13, 1)->card.value, 9);

  generatedBoardFree(&board);
  levelConfigFree(&cfg);
  slugArrayFree(&biomes);
}

Test(board_gen, chest_placement_valid_rows) {
  Rng rng;
  rng.state = 42;
  LevelConfig cfg = getLevelConfig(2);
  SlugArray biomes = makeBiomes(SLUG_ABYSS, NULL);
  GeneratedBoard board = generateBoard(&cfg, 2, &biomes, &rng);

  for (int row = 0; row < 15; ++row) {
    for (int col = 0; col < 3; ++col) {
      if (boardGet(&board.slots, row, col)->card.cardType == CARD_TYPE_PLACE) {
        cr_assert_leq(row, 11);
      }
    }
  }

  generatedBoardFree(&board);
  levelConfigFree(&cfg);
  slugArrayFree(&biomes);
}

Test(board_gen, no_monster_first_row_many_seeds) {
  for (int seed = 0; seed < 100; ++seed) {
    Rng rng;
    rng.state = (uint32_t)seed;
    LevelConfig cfg = getLevelConfig(1);
    SlugArray biomes = makeBiomes(SLUG_FOREST, SLUG_CAVE);
    GeneratedBoard board = generateBoard(&cfg, 1, &biomes, &rng);

    for (int col = 0; col < 3; ++col) {
      cr_assert_neq(boardGet(&board.slots, 0, col)->card.cardType, CARD_TYPE_MONSTER);
    }

    generatedBoardFree(&board);
    levelConfigFree(&cfg);
    slugArrayFree(&biomes);
  }
}

Test(board_gen, last_row_special_many_seeds) {
  for (int seed = 0; seed < 100; ++seed) {
    Rng rng;
    rng.state = (uint32_t)seed;
    LevelConfig cfg1 = getLevelConfig(1);
    SlugArray biomes = makeBiomes(SLUG_FOREST, SLUG_CAVE);
    GeneratedBoard board1 = generateBoard(&cfg1, 1, &biomes, &rng);

    bool hasSpecial = false;
    for (int col = 0; col < 3; ++col) {
      CardType type = boardGet(&board1.slots, 14, col)->card.cardType;
      if (type == CARD_TYPE_BIOME || type == CARD_TYPE_END_CARD) {
        hasSpecial = true;
      }
    }
    cr_assert(hasSpecial);

    generatedBoardFree(&board1);
    levelConfigFree(&cfg1);
    slugArrayFree(&biomes);

    Rng rng6;
    rng6.state = (uint32_t)seed;
    LevelConfig cfg6 = getLevelConfig(6);
    SlugArray empty = makeBiomes(NULL, NULL);
    GeneratedBoard board6 = generateBoard(&cfg6, 6, &empty, &rng6);

    bool hasEnd = false;
    for (int col = 0; col < 3; ++col) {
      if (boardGet(&board6.slots, 14, col)->card.cardType == CARD_TYPE_END_CARD) {
        hasEnd = true;
      }
    }
    cr_assert(hasEnd);

    generatedBoardFree(&board6);
    levelConfigFree(&cfg6);
    slugArrayFree(&empty);
  }
}

Test(board_gen, boss_always_center_many_seeds) {
  for (int seed = 0; seed < 100; ++seed) {
    Rng rng;
    rng.state = (uint32_t)seed;
    LevelConfig cfg = getLevelConfig(3);
    SlugArray biomes = makeBiomes(SLUG_UNDERWORLD, NULL);
    GeneratedBoard board = generateBoard(&cfg, 3, &biomes, &rng);

    cr_assert_eq(boardGet(&board.slots, 13, 1)->card.cardType, CARD_TYPE_MONSTER);
    cr_assert_geq(boardGet(&board.slots, 13, 1)->card.value, 1);

    generatedBoardFree(&board);
    levelConfigFree(&cfg);
    slugArrayFree(&biomes);
  }
}