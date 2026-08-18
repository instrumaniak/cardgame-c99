// src/logic/turn_flow.h — Turn sequence orchestrator
// Pure game logic layer: no raylib includes, no I/O
#ifndef CARDGAME_LOGIC_TURN_FLOW_H
#define CARDGAME_LOGIC_TURN_FLOW_H

#include "core/types.h"

// Main card interaction entry point.
// Validates the drop, resolves the card effect, handles special types
// (biome/place/end), applies carrot, caps/clamps stats.
// Returns the CardEffect (check soundEffect to play SFX).
// soundEffect is Sfx::None if the drop was invalid.
CardEffect playCard(GameState *gameState, int row, int col, Rng *rng);

// Check for passive monster attack from the row below.
// Applies damage, ring-of-courage, spawns loot to replace the monster.
// Sets status to MonsterAttack if a monster was found.
void checkMonsterPlay(GameState *gameState, Rng *rng);

// Advance to next turn after card resolution.
// Checks for death (athelas saves once), advances the row, sets status to Ready.
void nextTurn(GameState *gameState);

// Handle hero death — sets status to Lose.
// Returns the gold reward (hero.gold / 2) to be added to the account.
int die(GameState *gameState);

#endif // CARDGAME_LOGIC_TURN_FLOW_H