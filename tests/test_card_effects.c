// tests/test_card_effects.c — Unit tests for card effect resolution
#include "core/components.h"
#include "core/slugs.h"
#include "core/types.h"
#include "logic/card_effects.h"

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

static void makeMonster(GameCard *card, int value) {
  memset(card, 0, sizeof(*card));
  snprintf(card->slug, sizeof(card->slug), "%s", SLUG_FOREST);
  card->cardType = CARD_TYPE_MONSTER;
  card->value = value;
  snprintf(card->name, sizeof(card->name), "%s", "Forest Monster");
}

static void makeShield(GameCard *card, int value) {
  memset(card, 0, sizeof(*card));
  snprintf(card->slug, sizeof(card->slug), "%s", SLUG_WOODEN_SHIELD);
  card->cardType = CARD_TYPE_SHIELD;
  card->value = value;
  snprintf(card->name, sizeof(card->name), "%s", "Wooden Shield");
}

static void makeHeal(GameCard *card, int value) {
  memset(card, 0, sizeof(*card));
  snprintf(card->slug, sizeof(card->slug), "%s", SLUG_MINOR_HEALING_POTION);
  card->cardType = CARD_TYPE_HEAL;
  card->value = value;
  snprintf(card->name, sizeof(card->name), "%s", "Minor Healing Potion");
}

static void makeGold(GameCard *card, int value) {
  memset(card, 0, sizeof(*card));
  snprintf(card->slug, sizeof(card->slug), "%s", SLUG_ONE_COIN);
  card->cardType = CARD_TYPE_GOLD;
  card->value = value;
  snprintf(card->name, sizeof(card->name), "%s", "Coin");
}

static void pushItem(CardArray *items, const char *slug) {
  GameCard card;
  makeItem(&card, slug);
  cardArrayPush(items, card);
}

Test(card_effects, monster_basic) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  GameCard monster;
  makeMonster(&monster, 5);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.damage, 5);
  cr_assert_eq(player.health.current, 15);
  cr_assert_eq(player.shield.value, 0);
  cr_assert_eq(effect.goldEarned, 0);

  cardArrayFree(&items);
}

Test(card_effects, monster_shield_absorbs_all) {
  PlayerState player;
  makePlayer(&player, 20, 20, 10);
  CardArray items;
  cardArrayInit(&items);
  GameCard monster;
  makeMonster(&monster, 5);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.damage, 0);
  cr_assert_eq(player.health.current, 20);
  cr_assert_eq(player.shield.value, 5);

  cardArrayFree(&items);
}

Test(card_effects, monster_shield_partial) {
  PlayerState player;
  makePlayer(&player, 20, 20, 3);
  CardArray items;
  cardArrayInit(&items);
  GameCard monster;
  makeMonster(&monster, 10);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.damage, 7);
  cr_assert_eq(player.health.current, 13);
  cr_assert_eq(player.shield.value, 0);

  cardArrayFree(&items);
}

Test(card_effects, monster_one_skull) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);
  GameCard monster;
  makeMonster(&monster, 5);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.damage, 6);
  cr_assert_eq(player.health.current, 14);

  cardArrayFree(&items);
}

Test(card_effects, monster_three_skulls) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_MONSTER_SKULL);
  pushItem(&items, SLUG_MONSTER_SKULL);
  GameCard monster;
  makeMonster(&monster, 5);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.damage, 8);
  cr_assert_eq(player.health.current, 12);

  cardArrayFree(&items);
}

Test(card_effects, monster_dragon_wing) {
  PlayerState player;
  makePlayer(&player, 20, 20, 10);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_DRAGON_WING);
  GameCard monster;
  makeMonster(&monster, 3);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.damage, 2);
  cr_assert_eq(player.shield.value, 0);

  cardArrayFree(&items);
}

Test(card_effects, monster_two_dragon_wings) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_DRAGON_WING);
  pushItem(&items, SLUG_DRAGON_WING);
  GameCard monster;
  makeMonster(&monster, 1);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.damage, 0);
  cr_assert_eq(player.shield.value, 1);

  cardArrayFree(&items);
}

Test(card_effects, monster_one_emerald) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_EMERALD);
  GameCard monster;
  makeMonster(&monster, 5);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.goldEarned, 4);
  cr_assert_eq(player.gold.amount, 4);

  cardArrayFree(&items);
}

Test(card_effects, monster_two_emeralds) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_EMERALD);
  pushItem(&items, SLUG_EMERALD);
  GameCard monster;
  makeMonster(&monster, 5);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.goldEarned, 8);
  cr_assert_eq(player.gold.amount, 8);

  cardArrayFree(&items);
}

Test(card_effects, monster_ring_of_courage) {
  PlayerState player;
  makePlayer(&player, 6, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_COURAGE);
  GameCard monster;
  makeMonster(&monster, 5);

  CardEffect effect = resolveMonster(&monster, &player, &items);
  cr_assert_eq(effect.damage, 5);
  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(player.shield.value, 5);

  cardArrayFree(&items);
}

Test(card_effects, monster_ring_of_courage_not_one_hp) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_COURAGE);
  GameCard monster;
  makeMonster(&monster, 5);

  resolveMonster(&monster, &player, &items);
  cr_assert_eq(player.shield.value, 0);

  cardArrayFree(&items);
}

Test(card_effects, monster_athelas_prevents_death) {
  PlayerState player;
  makePlayer(&player, 1, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_ATHELAS);
  GameCard monster;
  makeMonster(&monster, 5);

  resolveMonster(&monster, &player, &items);
  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(player.athelasUsed, true);
  cr_assert_eq(items.count, 0);

  cardArrayFree(&items);
}

Test(card_effects, monster_athelas_not_used) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_ATHELAS);
  GameCard monster;
  makeMonster(&monster, 5);

  resolveMonster(&monster, &player, &items);
  cr_assert_eq(player.health.current, 5);
  cr_assert_eq(player.athelasUsed, false);
  cr_assert_eq(items.count, 1);

  cardArrayFree(&items);
}

Test(card_effects, shield_replaces_existing) {
  PlayerState player;
  makePlayer(&player, 20, 20, 10);
  CardArray items;
  cardArrayInit(&items);
  GameCard shield;
  makeShield(&shield, 5);

  CardEffect effect = resolveShield(&shield, &player, &items);
  cr_assert_eq(player.shield.value, 5);
  cr_assert_eq(effect.shieldGained, 5);

  cardArrayFree(&items);
}

Test(card_effects, shield_floors_at_zero) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  GameCard shield;
  makeShield(&shield, 0);

  resolveShield(&shield, &player, &items);
  cr_assert_eq(player.shield.value, 0);

  cardArrayFree(&items);
}

Test(card_effects, shield_shiny_bonus) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_SHINY_SHIELD);
  GameCard shield;
  makeShield(&shield, 5);

  resolveShield(&shield, &player, &items);
  cr_assert_eq(player.shield.value, 6);

  cardArrayFree(&items);
}

Test(card_effects, shield_rusty_penalty) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RUSTY_SHIELD);
  GameCard shield;
  makeShield(&shield, 5);

  resolveShield(&shield, &player, &items);
  cr_assert_eq(player.shield.value, 4);

  cardArrayFree(&items);
}

Test(card_effects, shield_rusty_floors_at_zero) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RUSTY_SHIELD);
  GameCard shield;
  makeShield(&shield, 0);

  resolveShield(&shield, &player, &items);
  cr_assert_eq(player.shield.value, 0);

  cardArrayFree(&items);
}

Test(card_effects, shield_ring_of_vitality_converts_to_heal) {
  PlayerState player;
  makePlayer(&player, 15, 20, 10);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_VITALITY);
  GameCard shield;
  makeShield(&shield, 5);

  CardEffect effect = resolveShield(&shield, &player, &items);
  cr_assert_eq(player.health.current, 20);
  cr_assert_eq(player.shield.value, 10);
  cr_assert_eq(effect.healed, 5);

  cardArrayFree(&items);
}

Test(card_effects, shield_ring_of_vitality_capped) {
  PlayerState player;
  makePlayer(&player, 23, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_VITALITY);
  GameCard shield;
  makeShield(&shield, 5);

  CardEffect effect = resolveShield(&shield, &player, &items);
  cr_assert_eq(player.health.current, 25);
  cr_assert_eq(effect.healed, 2);

  cardArrayFree(&items);
}

Test(card_effects, shield_cursed_shield_additive) {
  PlayerState player;
  makePlayer(&player, 20, 20, 10);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_CURSED_SHIELD);
  GameCard shield;
  makeShield(&shield, 5);

  CardEffect effect = resolveShield(&shield, &player, &items);
  cr_assert_eq(player.shield.value, 15);
  cr_assert_eq(effect.shieldGained, 5);

  cardArrayFree(&items);
}

Test(card_effects, shield_ring_of_vitality_overrides_cursed) {
  PlayerState player;
  makePlayer(&player, 0, 20, 10);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_VITALITY);
  pushItem(&items, SLUG_CURSED_SHIELD);
  GameCard shield;
  makeShield(&shield, 5);

  CardEffect effect = resolveShield(&shield, &player, &items);
  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(player.shield.value, 10);
  cr_assert_eq(effect.healed, 1);

  cardArrayFree(&items);
}

Test(card_effects, heal_basic) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  GameCard heal;
  makeHeal(&heal, 5);

  CardEffect effect = resolveHeal(&heal, &player, &items);
  cr_assert_eq(player.health.current, 15);
  cr_assert_eq(effect.healed, 5);

  cardArrayFree(&items);
}

Test(card_effects, heal_capped) {
  PlayerState player;
  makePlayer(&player, 18, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  GameCard heal;
  makeHeal(&heal, 5);

  CardEffect effect = resolveHeal(&heal, &player, &items);
  cr_assert_eq(player.health.current, 20);
  cr_assert_eq(effect.healed, 2);

  cardArrayFree(&items);
}

Test(card_effects, heal_at_max) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  GameCard heal;
  makeHeal(&heal, 5);

  CardEffect effect = resolveHeal(&heal, &player, &items);
  cr_assert_eq(player.health.current, 20);
  cr_assert_eq(effect.healed, 0);

  cardArrayFree(&items);
}

Test(card_effects, heal_raw_meat_bonus) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RAW_MEAT);
  GameCard heal;
  makeHeal(&heal, 5);

  CardEffect effect = resolveHeal(&heal, &player, &items);
  cr_assert_eq(player.health.current, 16);
  cr_assert_eq(effect.healed, 6);

  cardArrayFree(&items);
}

Test(card_effects, heal_rotten_meat_penalty) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_ROTTEN_MEAT);
  GameCard heal;
  makeHeal(&heal, 5);

  CardEffect effect = resolveHeal(&heal, &player, &items);
  cr_assert_eq(player.health.current, 14);
  cr_assert_eq(effect.healed, 4);

  cardArrayFree(&items);
}

Test(card_effects, heal_multiple_raw_meat) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RAW_MEAT);
  pushItem(&items, SLUG_RAW_MEAT);
  GameCard heal;
  makeHeal(&heal, 5);

  CardEffect effect = resolveHeal(&heal, &player, &items);
  cr_assert_eq(player.health.current, 17);
  cr_assert_eq(effect.healed, 7);

  cardArrayFree(&items);
}

Test(card_effects, heal_mixed_meat) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RAW_MEAT);
  pushItem(&items, SLUG_RAW_MEAT);
  pushItem(&items, SLUG_ROTTEN_MEAT);
  GameCard heal;
  makeHeal(&heal, 5);

  CardEffect effect = resolveHeal(&heal, &player, &items);
  cr_assert_eq(player.health.current, 16);
  cr_assert_eq(effect.healed, 6);

  cardArrayFree(&items);
}

Test(card_effects, heal_negative_floors_at_zero) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_ROTTEN_MEAT);
  pushItem(&items, SLUG_ROTTEN_MEAT);
  GameCard heal;
  makeHeal(&heal, 1);

  CardEffect effect = resolveHeal(&heal, &player, &items);
  cr_assert_eq(player.health.current, 10);
  cr_assert_eq(effect.healed, 0);

  cardArrayFree(&items);
}

Test(card_effects, gold_basic) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  Rng rng;
  rng.state = 42;
  GameCard gold;
  makeGold(&gold, 5);

  CardEffect effect = resolveGold(&gold, &player, &items, &rng);
  cr_assert_eq(player.gold.amount, 5);
  cr_assert_eq(effect.goldEarned, 5);

  cardArrayFree(&items);
}

Test(card_effects, gold_ruby_procs) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RUBY);
  // xorshift32 seed 4 produces rngRange(0,3) == 0 (25% proc)
  Rng rng;
  rng.state = 4;
  GameCard gold;
  makeGold(&gold, 5);

  resolveGold(&gold, &player, &items, &rng);
  cr_assert_eq(player.gold.amount, 5);
  cr_assert_eq(player.health.current, 21);

  cardArrayFree(&items);
}

Test(card_effects, gold_ruby_no_proc) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RUBY);
  Rng rng;
  rng.state = 1;
  GameCard gold;
  makeGold(&gold, 5);

  resolveGold(&gold, &player, &items, &rng);
  cr_assert_eq(player.gold.amount, 5);
  cr_assert_eq(player.health.current, 20);

  cardArrayFree(&items);
}

Test(card_effects, gold_amethyst_doubles) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_AMETHYST);
  Rng rng;
  rng.state = 42;
  GameCard gold;
  makeGold(&gold, 5);

  CardEffect effect = resolveGold(&gold, &player, &items, &rng);
  cr_assert_eq(player.gold.amount, 10);
  cr_assert_eq(effect.goldEarned, 10);
  cr_assert_eq(items.count, 0);

  cardArrayFree(&items);
}

Test(card_effects, gold_ring_of_greed) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RING_OF_GREED);
  Rng rng;
  rng.state = 42;
  GameCard gold;
  makeGold(&gold, 5);

  resolveGold(&gold, &player, &items, &rng);
  cr_assert_eq(player.gold.amount, 5);
  cr_assert_eq(player.health.current, 19);

  cardArrayFree(&items);
}

Test(card_effects, gold_amethyst_and_ring_of_greed) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_AMETHYST);
  pushItem(&items, SLUG_RING_OF_GREED);
  Rng rng;
  rng.state = 42;
  GameCard gold;
  makeGold(&gold, 5);

  resolveGold(&gold, &player, &items, &rng);
  cr_assert_eq(player.gold.amount, 10);
  cr_assert_eq(player.health.current, 19);
  cr_assert_eq(items.count, 1);
  cr_assert_str_eq(items.items[0].slug, SLUG_RING_OF_GREED);

  cardArrayFree(&items);
}

Test(card_effects, gold_ruby_and_amethyst) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  pushItem(&items, SLUG_RUBY);
  pushItem(&items, SLUG_AMETHYST);
  Rng rng;
  rng.state = 4;
  GameCard gold;
  makeGold(&gold, 5);

  resolveGold(&gold, &player, &items, &rng);
  cr_assert_eq(player.gold.amount, 10);
  cr_assert_eq(player.health.current, 21);
  cr_assert_eq(items.count, 1);
  cr_assert_str_eq(items.items[0].slug, SLUG_RUBY);

  cardArrayFree(&items);
}

Test(card_effects, item_returns_slug) {
  GameCard item;
  memset(&item, 0, sizeof(item));
  snprintf(item.slug, sizeof(item.slug), "%s", SLUG_RUBY);
  item.cardType = CARD_TYPE_ITEM;
  item.value = 0;
  snprintf(item.name, sizeof(item.name), "%s", "Ruby");

  CardEffect effect = resolveItem(&item);
  cr_assert_str_eq(effect.message, SLUG_RUBY);
  cr_assert_eq(effect.soundEffect, SFX_EQUIP);
}

Test(card_effects, drop_returns_slug) {
  GameCard drop;
  memset(&drop, 0, sizeof(drop));
  snprintf(drop.slug, sizeof(drop.slug), "%s", SLUG_MONSTER_EGG);
  drop.cardType = CARD_TYPE_DROP;
  drop.value = 0;
  snprintf(drop.name, sizeof(drop.name), "%s", "Monster Egg");

  CardEffect effect = resolveDrop(&drop);
  cr_assert_str_eq(effect.message, SLUG_MONSTER_EGG);
  cr_assert_eq(effect.soundEffect, SFX_CHEST);
}

Test(card_effects, place_returns_slug) {
  GameCard place;
  memset(&place, 0, sizeof(place));
  snprintf(place.slug, sizeof(place.slug), "%s", SLUG_CHEST);
  place.cardType = CARD_TYPE_PLACE;
  place.value = 0;
  snprintf(place.name, sizeof(place.name), "%s", "Chest");

  CardEffect effect = resolvePlace(&place);
  cr_assert_str_eq(effect.message, SLUG_CHEST);
  cr_assert_eq(effect.soundEffect, SFX_CHEST);
}

Test(card_effects, biome_returns_slug) {
  GameCard biome;
  memset(&biome, 0, sizeof(biome));
  snprintf(biome.slug, sizeof(biome.slug), "%s", SLUG_FOREST);
  biome.cardType = CARD_TYPE_BIOME;
  biome.value = 0;
  snprintf(biome.name, sizeof(biome.name), "%s", "Forest");

  CardEffect effect = resolveBiome(&biome);
  cr_assert_str_eq(effect.message, SLUG_FOREST);
  cr_assert_eq(effect.soundEffect, SFX_NONE);
}

Test(card_effects, end_returns_end_message) {
  CardEffect effect = resolveEnd();
  cr_assert_str_eq(effect.message, SLUG_END);
  cr_assert_eq(effect.soundEffect, SFX_WIN);
}

Test(card_effects, resolve_card_monster) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  Rng rng;
  rng.state = 42;
  GameCard monster;
  makeMonster(&monster, 5);

  CardEffect effect = resolveCard(&monster, &player, &items, &rng);
  cr_assert_eq(effect.damage, 5);
  cr_assert_eq(player.health.current, 15);

  cardArrayFree(&items);
}

Test(card_effects, resolve_card_shield) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  Rng rng;
  rng.state = 42;
  GameCard shield;
  makeShield(&shield, 5);

  resolveCard(&shield, &player, &items, &rng);
  cr_assert_eq(player.shield.value, 5);

  cardArrayFree(&items);
}

Test(card_effects, resolve_card_heal) {
  PlayerState player;
  makePlayer(&player, 10, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  Rng rng;
  rng.state = 42;
  GameCard heal;
  makeHeal(&heal, 5);

  resolveCard(&heal, &player, &items, &rng);
  cr_assert_eq(player.health.current, 15);

  cardArrayFree(&items);
}

Test(card_effects, resolve_card_gold) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  Rng rng;
  rng.state = 42;
  GameCard gold;
  makeGold(&gold, 5);

  resolveCard(&gold, &player, &items, &rng);
  cr_assert_eq(player.gold.amount, 5);

  cardArrayFree(&items);
}

Test(card_effects, resolve_card_item) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  Rng rng;
  rng.state = 42;
  GameCard item;
  memset(&item, 0, sizeof(item));
  snprintf(item.slug, sizeof(item.slug), "%s", SLUG_RUBY);
  item.cardType = CARD_TYPE_ITEM;

  CardEffect effect = resolveCard(&item, &player, &items, &rng);
  cr_assert_str_eq(effect.message, SLUG_RUBY);

  cardArrayFree(&items);
}

Test(card_effects, resolve_card_end) {
  PlayerState player;
  makePlayer(&player, 20, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  Rng rng;
  rng.state = 42;
  GameCard end;
  memset(&end, 0, sizeof(end));
  snprintf(end.slug, sizeof(end.slug), "%s", SLUG_END);
  end.cardType = CARD_TYPE_END_CARD;

  CardEffect effect = resolveCard(&end, &player, &items, &rng);
  cr_assert_str_eq(effect.message, SLUG_END);
  cr_assert_eq(effect.soundEffect, SFX_WIN);

  cardArrayFree(&items);
}