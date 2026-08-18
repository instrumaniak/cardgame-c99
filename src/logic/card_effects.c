// src/logic/card_effects.c — Card effect resolution implementations
#include "logic/card_effects.h"

#include "core/slugs.h"
#include "core/components.h"
#include "logic/combat.h"
#include "logic/items.h"

#include <stdio.h>
#include <string.h>

CardEffect resolveCard(const GameCard *card, PlayerState *player, CardArray *items, Rng *rng) {
  switch (card->cardType) {
  case CARD_TYPE_MONSTER:
    return resolveMonster(card, player, items);
  case CARD_TYPE_SHIELD:
    return resolveShield(card, player, items);
  case CARD_TYPE_HEAL:
    return resolveHeal(card, player, items);
  case CARD_TYPE_GOLD:
    return resolveGold(card, player, items, rng);
  case CARD_TYPE_ITEM:
    return resolveItem(card);
  case CARD_TYPE_DROP:
    return resolveDrop(card);
  case CARD_TYPE_PLACE:
    return resolvePlace(card);
  case CARD_TYPE_BIOME:
    return resolveBiome(card);
  case CARD_TYPE_END_CARD:
    return resolveEnd();
  default: {
    CardEffect effect;
    memset(&effect, 0, sizeof(effect));
    effect.soundEffect = SFX_NONE;
    return effect;
  }
  }
}

CardEffect resolveMonster(const GameCard *card, PlayerState *player, CardArray *items) {
  CombatResult combat = applyDamage(card->value, player, items);

  player->health.current -= combat.damageToPlayer;
  player->shield.value = combat.playerShieldRemaining;
  player->gold.amount += combat.goldGained;

  applyAthelas(player, items);

  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.damage = combat.damageToPlayer;
  effect.goldEarned = combat.goldGained;
  effect.soundEffect = SFX_HIT;
  if (combat.dodged) {
    snprintf(effect.message, sizeof(effect.message), "%s", "Dodged!");
  }
  return effect;
}

CardEffect resolveShield(const GameCard *card, PlayerState *player, const CardArray *items) {
  int shieldValue = card->value + getShieldCardModifier(items);
  if (shieldValue < 0) {
    shieldValue = 0;
  }

  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.soundEffect = SFX_SHIELD;

  if (hasItem(items, SLUG_RING_OF_VITALITY)) {
    int previousHp = player->health.current;
    player->health.current += shieldValue;
    int maxHp = calcMaxHp(items, player->health.max);
    if (player->health.current > maxHp) {
      player->health.current = maxHp;
    }
    effect.healed = player->health.current - previousHp;
  } else if (hasItem(items, SLUG_CURSED_SHIELD)) {
    player->shield.value += shieldValue;
    effect.shieldGained = shieldValue;
  } else {
    player->shield.value = shieldValue;
    effect.shieldGained = shieldValue;
  }

  return effect;
}

CardEffect resolveHeal(const GameCard *card, PlayerState *player, const CardArray *items) {
  int heal = card->value + getHealCardModifier(items);
  if (heal < 0) {
    heal = 0;
  }

  int previousHp = player->health.current;
  player->health.current += heal;
  int maxHp = calcMaxHp(items, player->health.max);
  if (player->health.current > maxHp) {
    player->health.current = maxHp;
  }

  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.healed = player->health.current - previousHp;
  effect.soundEffect = SFX_EQUIP;
  return effect;
}

CardEffect resolveGold(const GameCard *card, PlayerState *player, CardArray *items, Rng *rng) {
  player->gold.amount += card->value;
  int goldEarned = card->value;

  if (hasItem(items, SLUG_RUBY)) {
    if (rngRange(rng, 0, 3) == 0) {
      player->health.current += 1;
    }
  }

  if (hasItem(items, SLUG_AMETHYST)) {
    player->gold.amount += card->value;
    goldEarned += card->value;
  }

  if (hasItem(items, SLUG_RING_OF_GREED)) {
    player->health.current -= 1;
  }

  // Remove amethyst after applying its effect
  removeFirstItem(items, SLUG_AMETHYST);

  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.goldEarned = goldEarned;
  effect.soundEffect = SFX_COINS;
  return effect;
}

CardEffect resolveItem(const GameCard *card) {
  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  snprintf(effect.message, sizeof(effect.message), "%s", card->slug);
  effect.soundEffect = SFX_EQUIP;
  return effect;
}

CardEffect resolveDrop(const GameCard *card) {
  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  snprintf(effect.message, sizeof(effect.message), "%s", card->slug);
  effect.soundEffect = SFX_CHEST;
  return effect;
}

CardEffect resolvePlace(const GameCard *card) {
  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  snprintf(effect.message, sizeof(effect.message), "%s", card->slug);
  effect.soundEffect = SFX_CHEST;
  return effect;
}

CardEffect resolveBiome(const GameCard *card) {
  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  snprintf(effect.message, sizeof(effect.message), "%s", card->slug);
  effect.soundEffect = SFX_NONE;
  return effect;
}

CardEffect resolveEnd(void) {
  CardEffect effect;
  memset(&effect, 0, sizeof(effect));
  snprintf(effect.message, sizeof(effect.message), "%s", SLUG_END);
  effect.soundEffect = SFX_WIN;
  return effect;
}