// tests/test_integration.c — Integration tests for combat + items interaction
#include "core/components.h"
#include "core/slugs.h"
#include "core/types.h"
#include "logic/card_effects.h"
#include "logic/turn_flow.h"

#include <criterion/criterion.h>

#include <stdio.h>
#include <string.h>

static GameCard makeItem(const char *slug) {
  GameCard card;
  memset(&card, 0, sizeof(card));
  snprintf(card.slug, sizeof(card.slug), "%s", slug);
  card.cardType = CARD_TYPE_ITEM;
  card.value = 0;
  snprintf(card.name, sizeof(card.name), "%s", slug);
  return card;
}

static void makePlayer(PlayerState *player, int hp, int maxHp, int shield) {
  memset(player, 0, sizeof(*player));
  player->health.current = hp;
  player->health.max = maxHp;
  player->shield.value = shield;
  player->gold.amount = 0;
  player->athelasUsed = false;
}

static GameCard makeMonster(int value) {
  GameCard card;
  memset(&card, 0, sizeof(card));
  snprintf(card.slug, sizeof(card.slug), "%s", SLUG_FOREST);
  card.cardType = CARD_TYPE_MONSTER;
  card.value = value;
  snprintf(card.name, sizeof(card.name), "%s", "Forest Monster");
  return card;
}

static void makeGame(GameState *gs) {
  gameStateInit(gs);
  makePlayer(&gs->player, 20, 20, 0);
  boardResize(&gs->board, 3, 3);
  gs->status = GAME_STATUS_READY;
  gs->currentLevel = 1;
  gs->currentRow = 0;
  gs->currentCol = 1;
  gs->goldEarned = 0;
  gs->inChest = false;
  gs->chestRowsRemaining = 0;
}

static void placeCard(GameState *gs, int row, int col, const GameCard *card) {
  CardSlot *slot = boardGet(&gs->board, row, col);
  slot->card = *card;
  slot->revealed = false;
  slot->consumed = false;
}

Test(integration, cursed_shield_caps_health_through_monster_damage) {
  GameState gs;
  makeGame(&gs);
  cardArrayPush(&gs.player.inventory.items, makeItem(SLUG_CURSED_SHIELD));
  GameCard monster = makeMonster(5);
  placeCard(&gs, 0, 1, &monster);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 1, &rng);

  cr_assert_eq(gs.player.health.current, 1);
  cr_assert_eq(gs.player.shield.value, 0);
  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(gs.currentRow, 1);

  gameStateFree(&gs);
}

Test(integration, cursed_shield_with_ring_of_courage_grants_shield_at_1_hp) {
  PlayerState player;
  makePlayer(&player, 6, 20, 0);
  CardArray items;
  cardArrayInit(&items);
  cardArrayPush(&items, makeItem(SLUG_CURSED_SHIELD));
  cardArrayPush(&items, makeItem(SLUG_RING_OF_COURAGE));

  GameCard monster = makeMonster(5);
  resolveMonster(&monster, &player, &items);

  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(player.shield.value, 5);

  cardArrayFree(&items);
}

Test(integration, athelas_prevents_lethal_monster_damage_play_card) {
  GameState gs;
  makeGame(&gs);
  gs.player.health.current = 5;
  cardArrayPush(&gs.player.inventory.items, makeItem(SLUG_ATHELAS));
  GameCard monster = makeMonster(5);
  placeCard(&gs, 0, 1, &monster);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 1, &rng);

  cr_assert_eq(gs.player.health.current, 1);
  cr_assert_eq(gs.player.athelasUsed, true);
  cr_assert_eq(gs.player.inventory.items.count, 0);
  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(gs.currentRow, 1);

  gameStateFree(&gs);
}

Test(integration, athelas_combined_with_shield_absorbs_partial_damage) {
  PlayerState player;
  makePlayer(&player, 2, 20, 3);
  CardArray items;
  cardArrayInit(&items);
  cardArrayPush(&items, makeItem(SLUG_ATHELAS));

  GameCard monster = makeMonster(5);
  CardEffect effect = resolveMonster(&monster, &player, &items);

  cr_assert_eq(effect.damage, 2);
  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(player.shield.value, 0);
  cr_assert_eq(player.athelasUsed, true);
  cr_assert_eq(items.count, 0);

  cardArrayFree(&items);
}

Test(integration, ring_of_courage_triggers_with_shield_and_monster_skull) {
  PlayerState player;
  makePlayer(&player, 4, 20, 3);
  CardArray items;
  cardArrayInit(&items);
  cardArrayPush(&items, makeItem(SLUG_RING_OF_COURAGE));
  cardArrayPush(&items, makeItem(SLUG_MONSTER_SKULL));

  GameCard monster = makeMonster(5);
  CardEffect effect = resolveMonster(&monster, &player, &items);

  cr_assert_eq(effect.damage, 3);
  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(player.shield.value, 5);

  cardArrayFree(&items);
}

Test(integration, ring_bonus_not_fired_without_exactly_one_hp) {
  PlayerState player;
  makePlayer(&player, 4, 20, 3);
  CardArray items;
  cardArrayInit(&items);
  cardArrayPush(&items, makeItem(SLUG_MONSTER_SKULL));

  GameCard monster = makeMonster(5);
  resolveMonster(&monster, &player, &items);

  cr_assert_eq(player.health.current, 1);
  cr_assert_eq(player.shield.value, 0);

  cardArrayFree(&items);
}