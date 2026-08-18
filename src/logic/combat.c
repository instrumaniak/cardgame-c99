// src/logic/combat.c — Combat damage calculation with shield absorption
#include "logic/combat.h"

#include "core/slugs.h"
#include "logic/items.h"

#include <string.h>

CombatResult applyDamage(int baseDamage, const PlayerState *player, const CardArray *items) {
  CombatResult result;
  memset(&result, 0, sizeof(result));

  int damage = baseDamage + getMonsterCardModifier(items);

  int dragonWingCount = 0;
  bool hasDragonWing = false;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_DRAGON_WING) == 0) {
      dragonWingCount++;
      hasDragonWing = true;
    }
  }

  int effectiveShield = player->shield.value;
  if (hasDragonWing) {
    effectiveShield = dragonWingCount;
  }

  int overflowDamage = 0;
  if (effectiveShield > 0) {
    int remaining = effectiveShield - damage;
    if (remaining < 0) {
      overflowDamage = -remaining;
      remaining = 0;
    }
    result.shieldAbsorbed = effectiveShield - remaining;
    result.playerShieldRemaining = remaining;
    result.damageToPlayer = overflowDamage;
  } else {
    result.damageToPlayer = damage;
    result.playerShieldRemaining = 0;
    result.shieldAbsorbed = 0;
  }

  result.goldGained = 0;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_EMERALD) == 0) {
      result.goldGained += 4;
    }
  }

  int lifeAfterDamage = player->health.current - result.damageToPlayer;
  if (lifeAfterDamage == 1) {
    int ringBonus = 0;
    for (int i = 0; i < items->count; ++i) {
      if (strcmp(items->items[i].slug, SLUG_RING_OF_COURAGE) == 0) {
        ringBonus += 5;
      }
    }
    result.playerShieldRemaining += ringBonus;
  }

  result.dodged = false;

  return result;
}

ShieldData applyToShield(int damage, ShieldData shield) {
  ShieldData result;
  memset(&result, 0, sizeof(result));
  int remaining = shield.value - damage;
  if (remaining < 0) {
    result.value = 0;
  } else {
    result.value = remaining;
  }
  return result;
}

bool checkInvisibilityCloak(const CardArray *items, int currentHp) {
  if (currentHp <= 0) {
    return false;
  }
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_INVISIBILITY_CLOAK) == 0) {
      return currentHp % 2 == 0;
    }
  }
  return false;
}

int calcMaxHp(const CardArray *items, int baseMax) {
  int modifier = getHeroLifeMaxModifier(items, baseMax);
  return baseMax + modifier;
}