// src/logic/items.c — Item effects and modifier calculation implementations
#include "logic/items.h"

#include "core/slugs.h"
#include "core/components.h"

#include <stdio.h>
#include <string.h>

bool hasItem(const CardArray *items, const char *slug) {
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, slug) == 0) {
      return true;
    }
  }
  return false;
}

bool removeFirstItem(CardArray *items, const char *slug) {
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, slug) == 0) {
      cardArrayRemove(items, i);
      return true;
    }
  }
  return false;
}

int getMonsterCardModifier(const CardArray *items) {
  int modifier = 0;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_MONSTER_SKULL) == 0) {
      modifier += 1;
    }
  }
  return modifier;
}

int getHealCardModifier(const CardArray *items) {
  int modifier = 0;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_RAW_MEAT) == 0) {
      modifier += 1;
    } else if (strcmp(items->items[i].slug, SLUG_ROTTEN_MEAT) == 0) {
      modifier -= 1;
    }
  }
  return modifier;
}

int getShieldCardModifier(const CardArray *items) {
  int modifier = 0;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_SHINY_SHIELD) == 0) {
      modifier += 1;
    } else if (strcmp(items->items[i].slug, SLUG_RUSTY_SHIELD) == 0) {
      modifier -= 1;
    }
  }
  return modifier;
}

int getHeroLifeMaxModifier(const CardArray *items, int heroLifeMax) {
  int modifier = 0;
  bool hasCursedShield = false;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_OMELETTE) == 0) {
      modifier += 3;
    } else if (strcmp(items->items[i].slug, SLUG_RING_OF_VITALITY) == 0) {
      modifier += 5;
    } else if (strcmp(items->items[i].slug, SLUG_CURSED_SHIELD) == 0) {
      hasCursedShield = true;
    }
  }
  return hasCursedShield ? -(heroLifeMax - 1) : modifier;
}

int getNbRowsHidden(const CardArray *items) {
  int count = 0;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_MONSTER_EYE) == 0) {
      count++;
    }
  }
  if (count > 2) {
    return 2;
  }
  return count;
}

ComboResult checkMonsterEggCombo(const CardArray *items) {
  int eggCount = 0;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_MONSTER_EGG) == 0) {
      eggCount++;
    }
  }

  ComboResult result;
  memset(&result, 0, sizeof(result));
  cardArrayInit(&result.newItems);

  if (eggCount >= 3) {
    int removed = 0;
    for (int i = 0; i < items->count; ++i) {
      if (strcmp(items->items[i].slug, SLUG_MONSTER_EGG) == 0 && removed < 3) {
        removed++;
      } else {
        cardArrayPush(&result.newItems, items->items[i]);
      }
    }
    GameCard omelette;
    memset(&omelette, 0, sizeof(omelette));
    snprintf(omelette.slug, sizeof(omelette.slug), "%s", SLUG_OMELETTE);
    omelette.cardType = CARD_TYPE_ITEM;
    omelette.value = 0;
    snprintf(omelette.name, sizeof(omelette.name), "%s", "Omelette");
    snprintf(omelette.description, sizeof(omelette.description), "%s", "+3 max HP");
    cardArrayPush(&result.newItems, omelette);
    result.triggered = true;
    return result;
  }

  for (int i = 0; i < items->count; ++i) {
    cardArrayPush(&result.newItems, items->items[i]);
  }
  result.triggered = false;
  return result;
}

void applyAppleEffect(HealthData *health, const CardArray *items) {
  int modifier = getHeroLifeMaxModifier(items, health->max);
  int effectiveMax = health->max + modifier;
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_APPLE) == 0) {
      health->current += 10;
      if (health->current > effectiveMax) {
        health->current = effectiveMax;
      }
    }
  }
}

void applyRingOfProtection(ShieldData *shield, const CardArray *items) {
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_RING_OF_PROTECTION) == 0) {
      shield->value += 5;
    }
  }
}

void applyDragonWing(ShieldData *shield) {
  shield->value += 1;
}

void applyAthelas(PlayerState *player, CardArray *items) {
  if (player->athelasUsed) {
    return;
  }
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_ATHELAS) == 0) {
      if (player->health.current <= 0) {
        player->health.current = 1;
        player->athelasUsed = true;
        cardArrayRemove(items, i);
      }
      break;
    }
  }
}

bool applyCursedShield(PlayerState *player, const CardArray *items) {
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_CURSED_SHIELD) == 0) {
      if (player->health.current > 1) {
        player->health.current = 1;
      }
      return true;
    }
  }
  return false;
}

void applyAmethyst(GoldData *gold, CardArray *items) {
  for (int i = 0; i < items->count; ++i) {
    if (strcmp(items->items[i].slug, SLUG_AMETHYST) == 0) {
      gold->amount *= 2;
      cardArrayRemove(items, i);
      break;
    }
  }
}