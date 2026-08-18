// src/logic/items.h — Item effects and modifier calculation functions
// Pure game logic layer: no raylib includes
#ifndef CARDGAME_LOGIC_ITEMS_H
#define CARDGAME_LOGIC_ITEMS_H

#include "core/types.h"

typedef struct {
  bool triggered;
  CardArray newItems;
} ComboResult;

// Item lookup utilities
bool hasItem(const CardArray *items, const char *slug);
bool removeFirstItem(CardArray *items, const char *slug);

// Modifier calculations
int getMonsterCardModifier(const CardArray *items);
int getHealCardModifier(const CardArray *items);
int getShieldCardModifier(const CardArray *items);
int getHeroLifeMaxModifier(const CardArray *items, int heroLifeMax);
int getNbRowsHidden(const CardArray *items);

// Item combos and effects
ComboResult checkMonsterEggCombo(const CardArray *items);
void applyAppleEffect(HealthData *health, const CardArray *items);
void applyRingOfProtection(ShieldData *shield, const CardArray *items);
// Precondition: caller must verify shield was depleted before fight
void applyDragonWing(ShieldData *shield);
void applyAthelas(PlayerState *player, CardArray *items);
bool applyCursedShield(PlayerState *player, const CardArray *items);
void applyAmethyst(GoldData *gold, CardArray *items);

#endif // CARDGAME_LOGIC_ITEMS_H