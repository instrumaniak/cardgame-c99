// src/logic/combat.h — Combat damage calculation with shield absorption
// Pure game logic layer: no raylib function calls
#ifndef CARDGAME_LOGIC_COMBAT_H
#define CARDGAME_LOGIC_COMBAT_H

#include "core/types.h"

typedef struct {
  int damageToPlayer;
  int shieldAbsorbed;
  int playerShieldRemaining;
  bool dodged;
  int goldGained;
} CombatResult;

CombatResult applyDamage(int baseDamage, const PlayerState *player, const CardArray *items);

ShieldData applyToShield(int damage, ShieldData shield);

bool checkInvisibilityCloak(const CardArray *items, int currentHp);

int calcMaxHp(const CardArray *items, int baseMax);

#endif // CARDGAME_LOGIC_COMBAT_H