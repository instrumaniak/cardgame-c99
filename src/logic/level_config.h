// src/logic/level_config.h — Level configuration helpers for all 6 levels and chest sub-locations
// Pure game logic layer: no raylib includes
#ifndef CARDGAME_LOGIC_LEVEL_CONFIG_H
#define CARDGAME_LOGIC_LEVEL_CONFIG_H

#include "core/types.h"

// Level configuration lookup (levels 1-6)
LevelConfig getLevelConfig(int level);

// Chest sub-location configuration (regular and golden chests)
LevelConfig getChestConfig(const char *chestType, int level);

// Available biomes for a level, excluding visited ones
void getAvailableBiomes(int level, const SlugArray *visited, SlugArray *out);

void levelConfigFree(LevelConfig *config);

#endif // CARDGAME_LOGIC_LEVEL_CONFIG_H