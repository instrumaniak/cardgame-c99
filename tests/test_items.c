// tests/test_items.c — Unit tests for item system
#include "core/components.h"
#include "core/slugs.h"
#include "core/types.h"
#include "logic/items.h"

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

static void pushItem(CardArray *items, const char *slug) {
  GameCard card;
  makeItem(&card, slug);
  cardArrayPush(items, card);
}

Test(items, monster_modifier_none) {
  CardArray items;
  cardArrayInit(&items);
  cr_assert_eq(getMonsterCardModifier(&items), 0);
  cardArrayFree(&items);
}

Test(items, monster_modifier_one_skull) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);
  cr_assert_eq(getMonsterCardModifier(&items), 1);
  cardArrayFree(&items);
}

Test(items, monster_modifier_three_skulls) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_MONSTER_SKULL);
  cr_assert_eq(getMonsterCardModifier(&items), 3);
  cardArrayFree(&items);
}

Test(items, monster_modifier_ignores_others) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_OMELETTE);
  cr_assert_eq(getMonsterCardModifier(&items), 1);
  cardArrayFree(&items);
}

Test(items, heal_modifier_none) {
  CardArray items;
  cardArrayInit(&items);
  cr_assert_eq(getHealCardModifier(&items), 0);
  cardArrayFree(&items);
}

Test(items, heal_modifier_raw_meat) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RAW_MEAT);
  cr_assert_eq(getHealCardModifier(&items), 1);
  cardArrayFree(&items);
}

Test(items, heal_modifier_rotten_meat) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_ROTTEN_MEAT);
  cr_assert_eq(getHealCardModifier(&items), -1);
  cardArrayFree(&items);
}

Test(items, heal_modifier_mix) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RAW_MEAT);
  pushItem(&items, SLUG_RAW_MEAT);
  pushItem(&items, SLUG_ROTTEN_MEAT);
  cr_assert_eq(getHealCardModifier(&items), 1);
  cardArrayFree(&items);
}

Test(items, shield_modifier_none) {
  CardArray items;
  cardArrayInit(&items);
  cr_assert_eq(getShieldCardModifier(&items), 0);
  cardArrayFree(&items);
}

Test(items, shield_modifier_shiny) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_SHINY_SHIELD);
  cr_assert_eq(getShieldCardModifier(&items), 1);
  cardArrayFree(&items);
}

Test(items, shield_modifier_rusty) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RUSTY_SHIELD);
  cr_assert_eq(getShieldCardModifier(&items), -1);
  cardArrayFree(&items);
}

Test(items, shield_modifier_mix) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_SHINY_SHIELD);
  pushItem(&items, SLUG_RUSTY_SHIELD);
  pushItem(&items, SLUG_RUSTY_SHIELD);
  cr_assert_eq(getShieldCardModifier(&items), -1);
  cardArrayFree(&items);
}

Test(items, life_max_modifier_none) {
  CardArray items;
  cardArrayInit(&items);
  cr_assert_eq(getHeroLifeMaxModifier(&items, 100), 0);
  cardArrayFree(&items);
}

Test(items, life_max_modifier_omelette) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_OMELETTE);
  cr_assert_eq(getHeroLifeMaxModifier(&items, 100), 3);
  cardArrayFree(&items);
}

Test(items, life_max_modifier_ring_of_vitality) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_VITALITY);
  cr_assert_eq(getHeroLifeMaxModifier(&items, 100), 5);
  cardArrayFree(&items);
}

Test(items, life_max_modifier_multiple_omelettes) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_OMELETTE);
  pushItem(&items, SLUG_OMELETTE);
  pushItem(&items, SLUG_OMELETTE);
  cr_assert_eq(getHeroLifeMaxModifier(&items, 100), 9);
  cardArrayFree(&items);
}

Test(items, life_max_modifier_cursed_shield) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_OMELETTE);
  pushItem(&items, SLUG_RING_OF_VITALITY);
  pushItem(&items, SLUG_CURSED_SHIELD);
  cr_assert_eq(getHeroLifeMaxModifier(&items, 100), -99);
  cardArrayFree(&items);
}

Test(items, life_max_modifier_cursed_shield_base_20) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_CURSED_SHIELD);
  cr_assert_eq(getHeroLifeMaxModifier(&items, 20), -19);
  cardArrayFree(&items);
}

Test(items, rows_hidden_none) {
  CardArray items;
  cardArrayInit(&items);
  cr_assert_eq(getNbRowsHidden(&items), 0);
  cardArrayFree(&items);
}

Test(items, rows_hidden_one_eye) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_EYE);
  cr_assert_eq(getNbRowsHidden(&items), 1);
  cardArrayFree(&items);
}

Test(items, rows_hidden_capped_at_two) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_EYE);
  pushItem(&items, SLUG_MONSTER_EYE);
  pushItem(&items, SLUG_MONSTER_EYE);
  cr_assert_eq(getNbRowsHidden(&items), 2);
  cardArrayFree(&items);
}

Test(items, egg_combo_no_eggs) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  pushItem(&items, SLUG_APPLE);

  ComboResult result = checkMonsterEggCombo(&items);
  cr_assert_eq(result.triggered, false);
  cr_assert_eq(result.newItems.count, 2);

  cardArrayFree(&result.newItems);
  cardArrayFree(&items);
}

Test(items, egg_combo_two_eggs) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_MONSTER_EGG);

  ComboResult result = checkMonsterEggCombo(&items);
  cr_assert_eq(result.triggered, false);

  cardArrayFree(&result.newItems);
  cardArrayFree(&items);
}

Test(items, egg_combo_three_eggs) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_MONSTER_EGG);

  ComboResult result = checkMonsterEggCombo(&items);
  cr_assert_eq(result.triggered, true);
  cr_assert_eq(result.newItems.count, 1);
  cr_assert_str_eq(result.newItems.items[0].slug, SLUG_OMELETTE);

  cardArrayFree(&result.newItems);
  cardArrayFree(&items);
}

Test(items, egg_combo_four_eggs) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_MONSTER_EGG);

  ComboResult result = checkMonsterEggCombo(&items);
  cr_assert_eq(result.triggered, true);
  cr_assert_eq(result.newItems.count, 2);
  int eggCount = 0;
  for (int i = 0; i < result.newItems.count; ++i) {
    if (strcmp(result.newItems.items[i].slug, SLUG_MONSTER_EGG) == 0) {
      eggCount++;
    }
  }
  cr_assert_eq(eggCount, 1);
  cr_assert_str_eq(result.newItems.items[result.newItems.count - 1].slug, SLUG_OMELETTE);

  cardArrayFree(&result.newItems);
  cardArrayFree(&items);
}

Test(items, egg_combo_with_others) {
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_MONSTER_EGG);
  pushItem(&items, SLUG_RING_OF_PROTECTION);

  ComboResult result = checkMonsterEggCombo(&items);
  cr_assert_eq(result.triggered, true);
  cr_assert_eq(result.newItems.count, 3);
  cr_assert_str_eq(result.newItems.items[0].slug, SLUG_APPLE);
  cr_assert_str_eq(result.newItems.items[1].slug, SLUG_RING_OF_PROTECTION);
  cr_assert_str_eq(result.newItems.items[2].slug, SLUG_OMELETTE);

  cardArrayFree(&result.newItems);
  cardArrayFree(&items);
}

Test(items, apple_effect_none) {
  HealthData health = {50, 100};
  CardArray items;
  cardArrayInit(&items);
  applyAppleEffect(&health, &items);
  cr_assert_eq(health.current, 50);
  cardArrayFree(&items);
}

Test(items, apple_effect_one) {
  HealthData health = {50, 100};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  applyAppleEffect(&health, &items);
  cr_assert_eq(health.current, 60);
  cardArrayFree(&items);
}

Test(items, apple_effect_capped) {
  HealthData health = {95, 100};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  applyAppleEffect(&health, &items);
  cr_assert_eq(health.current, 100);
  cardArrayFree(&items);
}

Test(items, apple_effect_multiple) {
  HealthData health = {30, 100};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  pushItem(&items, SLUG_APPLE);
  pushItem(&items, SLUG_APPLE);
  applyAppleEffect(&health, &items);
  cr_assert_eq(health.current, 60);
  cardArrayFree(&items);
}

Test(items, apple_effect_cursed_shield_caps_at_1) {
  HealthData health = {0, 20};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_CURSED_SHIELD);
  pushItem(&items, SLUG_APPLE);
  applyAppleEffect(&health, &items);
  cr_assert_eq(health.current, 1);
  cardArrayFree(&items);
}

Test(items, ring_of_protection_none) {
  ShieldData shield = {0};
  CardArray items;
  cardArrayInit(&items);
  applyRingOfProtection(&shield, &items);
  cr_assert_eq(shield.value, 0);
  cardArrayFree(&items);
}

Test(items, ring_of_protection_one) {
  ShieldData shield = {0};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_PROTECTION);
  applyRingOfProtection(&shield, &items);
  cr_assert_eq(shield.value, 5);
  cardArrayFree(&items);
}

Test(items, ring_of_protection_multiple) {
  ShieldData shield = {0};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_PROTECTION);
  pushItem(&items, SLUG_RING_OF_PROTECTION);
  applyRingOfProtection(&shield, &items);
  cr_assert_eq(shield.value, 10);
  cardArrayFree(&items);
}

Test(items, dragon_wing_plus_one) {
  ShieldData shield = {0};
  applyDragonWing(&shield);
  cr_assert_eq(shield.value, 1);
}

Test(items, dragon_wing_adds_to_existing) {
  ShieldData shield = {5};
  applyDragonWing(&shield);
  cr_assert_eq(shield.value, 6);
}

Test(items, athelas_none) {
  PlayerState player;
  memset(&player, 0, sizeof(player));
  player.health.current = 0;
  player.health.max = 100;
  player.athelasUsed = false;
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);

  applyAthelas(&player, &items);
  cr_assert_eq(player.health.current, 0);
  cr_assert_eq(items.count, 1);

  cardArrayFree(&items);
}

Test(items, athelas_prevents_death) {
  PlayerState player;
  memset(&player, 0, sizeof(player));
  player.health.current = 0;
  player.health.max = 100;
  player.athelasUsed = false;
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_ATHELAS);

  applyAthelas(&player, &items);
  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(player.athelasUsed, true);
  cr_assert_eq(items.count, 0);

  cardArrayFree(&items);
}

Test(items, athelas_already_used) {
  PlayerState player;
  memset(&player, 0, sizeof(player));
  player.health.current = 0;
  player.health.max = 100;
  player.athelasUsed = true;
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_ATHELAS);

  applyAthelas(&player, &items);
  cr_assert_eq(player.health.current, 0);
  cr_assert_eq(items.count, 1);

  cardArrayFree(&items);
}

Test(items, athelas_with_others) {
  PlayerState player;
  memset(&player, 0, sizeof(player));
  player.health.current = 0;
  player.health.max = 100;
  player.athelasUsed = false;
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  pushItem(&items, SLUG_ATHELAS);
  pushItem(&items, SLUG_RING_OF_PROTECTION);

  applyAthelas(&player, &items);
  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(items.count, 2);
  cr_assert_str_eq(items.items[0].slug, SLUG_APPLE);
  cr_assert_str_eq(items.items[1].slug, SLUG_RING_OF_PROTECTION);

  cardArrayFree(&items);
}

Test(items, cursed_shield_none) {
  PlayerState player;
  memset(&player, 0, sizeof(player));
  player.health.current = 50;
  player.health.max = 100;
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);

  bool applied = applyCursedShield(&player, &items);
  cr_assert_eq(applied, false);
  cr_assert_eq(player.health.max, 100);

  cardArrayFree(&items);
}

Test(items, cursed_shield_caps_hp) {
  PlayerState player;
  memset(&player, 0, sizeof(player));
  player.health.current = 50;
  player.health.max = 100;
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_CURSED_SHIELD);

  bool applied = applyCursedShield(&player, &items);
  cr_assert_eq(applied, true);
  cr_assert_eq(player.health.max, 100);
  cr_assert_eq(player.health.current, 1);

  cardArrayFree(&items);
}

Test(items, cursed_shield_hp_already_one) {
  PlayerState player;
  memset(&player, 0, sizeof(player));
  player.health.current = 1;
  player.health.max = 100;
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_CURSED_SHIELD);

  bool applied = applyCursedShield(&player, &items);
  cr_assert_eq(applied, true);
  cr_assert_eq(player.health.max, 100);
  cr_assert_eq(player.health.current, 1);

  cardArrayFree(&items);
}

Test(items, amethyst_none) {
  GoldData gold = {100};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);

  applyAmethyst(&gold, &items);
  cr_assert_eq(gold.amount, 100);
  cr_assert_eq(items.count, 1);

  cardArrayFree(&items);
}

Test(items, amethyst_doubles_and_removes) {
  GoldData gold = {50};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_AMETHYST);

  applyAmethyst(&gold, &items);
  cr_assert_eq(gold.amount, 100);
  cr_assert_eq(items.count, 0);

  cardArrayFree(&items);
}

Test(items, amethyst_with_others) {
  GoldData gold = {25};
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_APPLE);
  pushItem(&items, SLUG_AMETHYST);
  pushItem(&items, SLUG_RING_OF_PROTECTION);

  applyAmethyst(&gold, &items);
  cr_assert_eq(gold.amount, 50);
  cr_assert_eq(items.count, 2);
  cr_assert_str_eq(items.items[0].slug, SLUG_APPLE);
  cr_assert_str_eq(items.items[1].slug, SLUG_RING_OF_PROTECTION);

  cardArrayFree(&items);
}