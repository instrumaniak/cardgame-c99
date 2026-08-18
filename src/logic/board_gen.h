// src/logic/board_gen.h — Board generation from LevelConfig
// Pure game logic layer: no raylib includes
#ifndef CARDGAME_LOGIC_BOARD_GEN_H
#define CARDGAME_LOGIC_BOARD_GEN_H

#include "core/types.h"
#include "logic/level_config.h"

typedef struct {
  Board slots;
  char biome[64];
  bool hasEndCard;
} GeneratedBoard;

// Weighted random selection using cumulative distribution.
// Returns the index into weights[0..count-1].
int weightedPickIndex(const int *weights, int count, Rng *rng);

// Generate a full board for a level
GeneratedBoard
generateBoard(const LevelConfig *config, int level, const SlugArray *availableBiomes, Rng *rng);

// Spawn a random loot card after killing a monster
// Rates are modified by player items: horn(+20 heal), scales(+20 shield), fossil(+10 monster)
GameCard spawnLoot(const LevelConfig *config, const CardArray *items, Rng *rng);

void generatedBoardFree(GeneratedBoard *board);

#endif // CARDGAME_LOGIC_BOARD_GEN_H