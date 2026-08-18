// tests/test_combat.c — Unit tests for combat system
#include "core/components.h"
#include "core/slugs.h"
#include "core/types.h"
#include "logic/combat.h"

#include <criterion/criterion.h>

#include <stdio.h>
#include <string.h>

static void makeItem(GameCard *card, const char *slug) {
  memset(card, 0, sizeof(*card));
  snprintf(card->slug, sizeof(card->slug), "%s", slug);
  card->cardType = CARD_TYPE_ITEM;
  card->value = 0;
  snprintf(card->name, sizeof(card->name), "%s", slug);
}

static void makePlayer(PlayerState *player, int hp, int maxHp, int shield) {
  memset(player, 0, sizeof(*player));
  player->health.current = hp;
  player->health.max = maxHp;
  player->shield.value = shield;
  player->gold.amount = 0;
  player->athelasUsed = false;
}

static void pushItem(CardArray *items, const char *slug) {
  GameCard card;
  makeItem(&card, slug);
  cardArrayPush(items, card);
}

Test(combat, damage_no_shield) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.damageToPlayer, 5);
  cr_assert_eq(result.shieldAbsorbed, 0);
  cr_assert_eq(result.playerShieldRemaining, 0);
  cr_assert_eq(result.dodged, false);
  cr_assert_eq(result.goldGained, 0);

  cardArrayFree(&items);
}

Test(combat, damage_shield_absorbs_all) {
  PlayerState player;
  makePlayer(&player, 20, 20, 10);
  CardArray items;
  cardArrayInit(&items);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.damageToPlayer, 0);
  cr_assert_eq(result.shieldAbsorbed, 5);
  cr_assert_eq(result.playerShieldRemaining, 5);

  cardArrayFree(&items);
}

Test(combat, damage_shield_partial_overflow) {
  PlayerState player;
  makePlayer(&player, 20, 20, 3);
  CardArray items;
  cardArrayInit(&items);

  CombatResult result = applyDamage(10, &player, &items);
  cr_assert_eq(result.damageToPlayer, 7);
  cr_assert_eq(result.shieldAbsorbed, 3);
  cr_assert_eq(result.playerShieldRemaining, 0);

  cardArrayFree(&items);
}

Test(combat, damage_shield_equal_no_overflow) {
  PlayerState player;
  makePlayer(&player, 20, 20, 5);
  CardArray items;
  cardArrayInit(&items);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.damageToPlayer, 0);
  cr_assert_eq(result.shieldAbsorbed, 5);
  cr_assert_eq(result.playerShieldRemaining, 0);

  cardArrayFree(&items);
}

Test(combat, damage_one_skull) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.damageToPlayer, 6);

  cardArrayFree(&items);
}

Test(combat, damage_three_skulls) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_MONSTER_SKULL);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.damageToPlayer, 8);

  cardArrayFree(&items);
}

Test(combat, damage_skull_with_shield) {
  PlayerState player;
  makePlayer(&player, 20, 20, 5);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.damageToPlayer, 1);
  cr_assert_eq(result.shieldAbsorbed, 5);
  cr_assert_eq(result.playerShieldRemaining, 0);

  cardArrayFree(&items);
}

Test(combat, damage_dragon_wing_replaces_shield) {
  PlayerState player;
  makePlayer(&player, 20, 20, 10);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_DRAGON_WING);

  CombatResult result = applyDamage(3, &player, &items);
  cr_assert_eq(result.damageToPlayer, 2);
  cr_assert_eq(result.shieldAbsorbed, 1);
  cr_assert_eq(result.playerShieldRemaining, 0);

  cardArrayFree(&items);
}

Test(combat, damage_two_dragon_wings) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_DRAGON_WING);
  pushItem(&items, SLUG_DRAGON_WING);

  CombatResult result = applyDamage(1, &player, &items);
  cr_assert_eq(result.damageToPlayer, 0);
  cr_assert_eq(result.shieldAbsorbed, 1);
  cr_assert_eq(result.playerShieldRemaining, 1);

  cardArrayFree(&items);
}

Test(combat, damage_dragon_wing_no_shield) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_DRAGON_WING);

  CombatResult result = applyDamage(1, &player, &items);
  cr_assert_eq(result.damageToPlayer, 0);
  cr_assert_eq(result.shieldAbsorbed, 1);
  cr_assert_eq(result.playerShieldRemaining, 0);

  cardArrayFree(&items);
}

Test(combat, damage_one_emerald) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_EMERALD);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.goldGained, 4);

  cardArrayFree(&items);
}

Test(combat, damage_two_emeralds) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_EMERALD);
  pushItem(&items, SLUG_EMERALD);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.goldGained, 8);

  cardArrayFree(&items);
}

Test(combat, damage_emerald_with_others) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  pushItem(&items, SLUG_EMERALD);
  pushItem(&items, SLUG_RING_OF_PROTECTION);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.goldGained, 4);

  cardArrayFree(&items);
}

Test(combat, damage_ring_of_courage_at_one_hp) {
  PlayerState player;
  makePlayer(&player, 6, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_COURAGE);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.damageToPlayer, 5);
  cr_assert_eq(result.playerShieldRemaining, 5);

  cardArrayFree(&items);
}

Test(combat, damage_ring_of_courage_not_one_hp) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_COURAGE);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.playerShieldRemaining, 0);

  cardArrayFree(&items);
}

Test(combat, damage_ring_of_courage_multiple_stack) {
  PlayerState player;
  makePlayer(&player, 6, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_COURAGE);
  pushItem(&items, SLUG_RING_OF_COURAGE);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.playerShieldRemaining, 10);

  cardArrayFree(&items);
}

Test(combat, damage_ring_of_courage_with_shield) {
  PlayerState player;
  makePlayer(&player, 3, 20, 3);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_COURAGE);

  CombatResult result = applyDamage(5, &player, &items);
  cr_assert_eq(result.damageToPlayer, 2);
  cr_assert_eq(result.playerShieldRemaining, 5);

  cardArrayFree(&items);
}

Test(combat, damage_all_modifiers_compose) {
  PlayerState player;
  makePlayer(&player, 4, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_EMERALD);
  pushItem(&items, SLUG_RING_OF_COURAGE);
  pushItem(&items, SLUG_DRAGON_WING);

  CombatResult result = applyDamage(3, &player, &items);
  cr_assert_eq(result.damageToPlayer, 3);
  cr_assert_eq(result.shieldAbsorbed, 1);
  cr_assert_eq(result.playerShieldRemaining, 5);
  cr_assert_eq(result.goldGained, 4);

  cardArrayFree(&items);
}

Test(combat, damage_multiple_modifiers) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_EMERALD);
  pushItem(&items, SLUG_EMERALD);
  pushItem(&items, SLUG_DRAGON_WING);
  pushItem(&items, SLUG_DRAGON_WING);

  CombatResult result = applyDamage(3, &player, &items);
  cr_assert_eq(result.damageToPlayer, 3);
  cr_assert_eq(result.shieldAbsorbed, 2);
  cr_assert_eq(result.playerShieldRemaining, 0);
  cr_assert_eq(result.goldGained, 8);

  cardArrayFree(&items);
}

Test(combat, apply_to_shield_less) {
  ShieldData shield = {10};
  ShieldData result = applyToShield(3, shield);
  cr_assert_eq(result.value, 7);
}

Test(combat, apply_to_shield_equal) {
  ShieldData shield = {5};
  ShieldData result = applyToShield(5, shield);
  cr_assert_eq(result.value, 0);
}

Test(combat, apply_to_shield_greater) {
  ShieldData shield = {3};
  ShieldData result = applyToShield(10, shield);
  cr_assert_eq(result.value, 0);
}

Test(combat, apply_to_shield_zero) {
  ShieldData shield = {0};
  ShieldData result = applyToShield(5, shield);
  cr_assert_eq(result.value, 0);
}

Test(combat, cloak_no_item) {
  CardArray items;
  cardArrayInit(&items);
  cr_assert_eq(checkInvisibilityCloak(&items, 10), false);
  cr_assert_eq(checkInvisibilityCloak(&items, 7), false);
  cardArrayFree(&items);
}

Test(combat, cloak_even_life_dodges) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_INVISIBILITY_CLOAK);
  cr_assert_eq(checkInvisibilityCloak(&items, 10), true);
  cr_assert_eq(checkInvisibilityCloak(&items, 2), true);
  cardArrayFree(&items);
}

Test(combat, cloak_zero_hp_no_dodge) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_INVISIBILITY_CLOAK);
  cr_assert_eq(checkInvisibilityCloak(&items, 0), false);
  cardArrayFree(&items);
}

Test(combat, cloak_odd_life_no_dodge) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_INVISIBILITY_CLOAK);
  cr_assert_eq(checkInvisibilityCloak(&items, 7), false);
  cr_assert_eq(checkInvisibilityCloak(&items, 1), false);
  cr_assert_eq(checkInvisibilityCloak(&items, 3), false);
  cardArrayFree(&items);
}

Test(combat, calc_max_hp_no_items) {
  CardArray items;
  cardArrayInit(&items);
  cr_assert_eq(calcMaxHp(&items, 20), 20);
  cardArrayFree(&items);
}

Test(combat, calc_max_hp_cursed_shield) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_CURSED_SHIELD);
  cr_assert_eq(calcMaxHp(&items, 20), 1);
  cardArrayFree(&items);
}

Test(combat, calc_max_hp_ring_of_vitality) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_VITALITY);
  cr_assert_eq(calcMaxHp(&items, 20), 25);
  cardArrayFree(&items);
}

Test(combat, calc_max_hp_omelette) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_OMELETTE);
  cr_assert_eq(calcMaxHp(&items, 20), 23);
  cardArrayFree(&items);
}

Test(combat, calc_max_hp_multiple_omelettes) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_OMELETTE);
  pushItem(&items, SLUG_OMELETTE);
  cr_assert_eq(calcMaxHp(&items, 20), 26);
  cardArrayFree(&items);
}

Test(combat, calc_max_hp_cursed_shield_overrides) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_OMELETTE);
  pushItem(&items, SLUG_RING_OF_VITALITY);
  pushItem(&items, SLUG_CURSED_SHIELD);
  cr_assert_eq(calcMaxHp(&items, 20), 1);
  cardArrayFree(&items);
}