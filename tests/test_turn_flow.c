// tests/test_turn_flow.c — Unit tests for turn flow orchestrator
#include "core/components.h"
#include "core/slugs.h"
#include "core/types.h"
#include "logic/turn_flow.h"

#include <criterion/criterion.h>

#include <stdio.h>
#include <string.h>

static void makeCard(GameCard *card, CardType type, int value, const char *slug) {
  memset(card, 0, sizeof(*card));
  snprintf(card->slug, sizeof(card->slug), "%s", slug);
  card->cardType = type;
  card->value = value;
  snprintf(card->name, sizeof(card->name), "%s", slug);
}

static void makePlayer(PlayerState *player, int hp, int maxHp, int shield, int gold) {
  memset(player, 0, sizeof(*player));
  player->health.current = hp;
  player->health.max = maxHp;
  player->shield.value = shield;
  player->gold.amount = gold;
  player->athelasUsed = false;
}

static void makeGame(GameState *gs, int rows, int hp, int maxHp) {
  gameStateInit(gs);
  makePlayer(&gs->player, hp, maxHp, 0, 0);
  boardResize(&gs->board, rows, 3);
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

static void pushItem(GameState *gs, CardType type, int value, const char *slug) {
  GameCard card;
  makeCard(&card, type, value, slug);
  cardArrayPush(&gs->player.inventory.items, card);
}

Test(turn_flow, playCard_wrong_row) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_SHIELD, 5, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 1, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_NONE);
  cr_assert_eq(gs.player.shield.value, 0);
  cr_assert_eq(boardGet(&gs.board, 0, 1)->consumed, false);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_non_adjacent_column) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.currentCol = 0;
  GameCard card;
  makeCard(&card, CARD_TYPE_SHIELD, 5, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 2, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 2, &rng);
  cr_assert_eq(effect.soundEffect, SFX_NONE);
  cr_assert_eq(gs.player.shield.value, 0);
  cr_assert_eq(boardGet(&gs.board, 0, 2)->consumed, false);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_same_column_valid) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_SHIELD, 5, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_SHIELD);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_adjacent_column_valid) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_SHIELD, 5, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 2, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 2, &rng);
  cr_assert_eq(effect.soundEffect, SFX_SHIELD);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_consumed_slot) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_SHIELD, 5, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 1, &card);
  boardGet(&gs.board, 0, 1)->consumed = true;
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_NONE);
  cr_assert_eq(gs.player.shield.value, 0);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_shield) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_SHIELD, 5, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_SHIELD);
  cr_assert_eq(gs.player.shield.value, 5);
  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(boardGet(&gs.board, 0, 1)->consumed, true);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_heal) {
  GameState gs;
  makeGame(&gs, 3, 10, 20);
  gs.player.health.current = 5;
  GameCard card;
  makeCard(&card, CARD_TYPE_HEAL, 3, SLUG_MINOR_HEALING_POTION);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_EQUIP);
  cr_assert_eq(gs.player.health.current, 8);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_heal_caps) {
  GameState gs;
  makeGame(&gs, 3, 18, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_HEAL, 5, SLUG_MINOR_HEALING_POTION);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 1, &rng);
  cr_assert_eq(gs.player.health.current, 20);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_gold) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_GOLD, 7, SLUG_ONE_COIN);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_COINS);
  cr_assert_eq(gs.player.gold.amount, 7);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_monster) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_MONSTER, 3, SLUG_FOREST);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_HIT);
  cr_assert_eq(gs.player.health.current, 17);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_item) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_ITEM, 0, SLUG_APPLE);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_EQUIP);
  cr_assert_eq(gs.player.inventory.items.count, 1);
  cr_assert_str_eq(gs.player.inventory.items.items[0].slug, SLUG_APPLE);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_drop) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_DROP, 0, SLUG_MONSTER_EGG);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_CHEST);
  cr_assert_eq(gs.player.inventory.items.count, 1);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_carrot_moves) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.health.current = 10;
  pushItem(&gs, CARD_TYPE_ITEM, 0, SLUG_CARROT);
  GameCard card;
  makeCard(&card, CARD_TYPE_SHIELD, 0, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 2, &card);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 2, &rng);
  cr_assert_eq(gs.player.health.current, 11);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_carrot_stays) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.health.current = 10;
  pushItem(&gs, CARD_TYPE_ITEM, 0, SLUG_CARROT);
  GameCard card;
  makeCard(&card, CARD_TYPE_SHIELD, 0, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 1, &rng);
  cr_assert_eq(gs.player.health.current, 10);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_hp_capped_after_heal) {
  GameState gs;
  makeGame(&gs, 3, 19, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_HEAL, 5, SLUG_MINOR_HEALING_POTION);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 1, &rng);
  cr_assert_eq(gs.player.health.current, 20);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_hp_clamped_zero) {
  GameState gs;
  makeGame(&gs, 3, 1, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_MONSTER, 5, SLUG_FOREST);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 1, &rng);
  cr_assert_eq(gs.player.health.current, 0);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_shield_clamped_zero) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.shield.value = 0;
  GameCard card;
  makeCard(&card, CARD_TYPE_MONSTER, 5, SLUG_FOREST);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 1, &rng);
  cr_assert_geq(gs.player.shield.value, 0);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_biome) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_BIOME, 0, SLUG_FOREST);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  int prevLevel = gs.currentLevel;
  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_NONE);
  cr_assert_eq(gs.status, GAME_STATUS_NOT_READY);
  cr_assert_eq(gs.currentLevel, prevLevel + 1);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_place_enters_chest) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard card;
  makeCard(&card, CARD_TYPE_PLACE, 0, SLUG_CHEST);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_CHEST);
  cr_assert_eq(gs.status, GAME_STATUS_NOT_READY);
  cr_assert_eq(gs.inChest, true);
  cr_assert_str_eq(gs.chestType, SLUG_CHEST);

  gameStateFree(&gs);
}

Test(turn_flow, playCard_end_triggers_win) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.gold.amount = 100;
  GameCard card;
  makeCard(&card, CARD_TYPE_END_CARD, 0, SLUG_END);
  placeCard(&gs, 0, 1, &card);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_WIN);
  cr_assert_eq(gs.status, GAME_STATUS_WIN);
  cr_assert_eq(gs.goldEarned, 100);

  gameStateFree(&gs);
}

Test(turn_flow, checkMonsterPlay_no_monster_below) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.currentRow = 0;
  gs.currentCol = 1;
  gs.status = GAME_STATUS_HERO_DROP;
  Rng rng;
  rng.state = 42;

  checkMonsterPlay(&gs, &rng);
  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(gs.currentRow, 1);

  gameStateFree(&gs);
}

Test(turn_flow, checkMonsterPlay_monster_below) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard monster;
  makeCard(&monster, CARD_TYPE_MONSTER, 3, SLUG_FOREST);
  placeCard(&gs, 1, 1, &monster);
  gs.currentRow = 0;
  gs.currentCol = 1;
  gs.status = GAME_STATUS_HERO_DROP;
  Rng rng;
  rng.state = 42;

  checkMonsterPlay(&gs, &rng);

  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(gs.currentRow, 1);
  cr_assert_eq(gs.player.health.current, 17);
  cr_assert_str_neq(boardGet(&gs.board, 1, 1)->card.slug, SLUG_FOREST);

  gameStateFree(&gs);
}

Test(turn_flow, checkMonsterPlay_cloak_dodges) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.health.current = 10;
  pushItem(&gs, CARD_TYPE_ITEM, 0, SLUG_INVISIBILITY_CLOAK);
  GameCard monster;
  makeCard(&monster, CARD_TYPE_MONSTER, 5, SLUG_FOREST);
  placeCard(&gs, 1, 1, &monster);
  gs.currentRow = 0;
  gs.currentCol = 1;
  gs.status = GAME_STATUS_HERO_DROP;
  Rng rng;
  rng.state = 42;

  checkMonsterPlay(&gs, &rng);

  cr_assert_eq(gs.player.health.current, 10);
  cr_assert_eq(gs.status, GAME_STATUS_READY);

  gameStateFree(&gs);
}

Test(turn_flow, checkMonsterPlay_cloak_odd_no_dodge) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.health.current = 11;
  pushItem(&gs, CARD_TYPE_ITEM, 0, SLUG_INVISIBILITY_CLOAK);
  GameCard monster;
  makeCard(&monster, CARD_TYPE_MONSTER, 5, SLUG_FOREST);
  placeCard(&gs, 1, 1, &monster);
  gs.currentRow = 0;
  gs.currentCol = 1;
  gs.status = GAME_STATUS_HERO_DROP;
  Rng rng;
  rng.state = 42;

  checkMonsterPlay(&gs, &rng);

  cr_assert_eq(gs.player.health.current, 6);

  gameStateFree(&gs);
}

Test(turn_flow, nextTurn_death_without_athelas) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.health.current = 0;

  nextTurn(&gs);
  cr_assert_eq(gs.status, GAME_STATUS_LOSE);

  gameStateFree(&gs);
}

Test(turn_flow, nextTurn_athelas_saves) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.health.current = 0;
  pushItem(&gs, CARD_TYPE_ITEM, 0, SLUG_ATHELAS);

  nextTurn(&gs);
  cr_assert_eq(gs.player.health.current, 1);
  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(gs.currentRow, 1);

  bool found = false;
  for (int i = 0; i < gs.player.inventory.items.count; ++i) {
    if (strcmp(gs.player.inventory.items.items[i].slug, SLUG_ATHELAS) == 0) {
      found = true;
    }
  }
  cr_assert_eq(found, false);

  gameStateFree(&gs);
}

Test(turn_flow, nextTurn_normal_advance) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.health.current = 10;
  gs.currentRow = 0;

  nextTurn(&gs);
  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(gs.currentRow, 1);

  gameStateFree(&gs);
}

Test(turn_flow, die_sets_lose) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  gs.player.gold.amount = 50;

  int reward = die(&gs);
  cr_assert_eq(gs.status, GAME_STATUS_LOSE);
  cr_assert_eq(reward, 25);
  cr_assert_eq(gs.goldEarned, 25);

  gameStateFree(&gs);
}

Test(turn_flow, full_turn_shield_then_ready) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard shield;
  makeCard(&shield, CARD_TYPE_SHIELD, 4, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 1, &shield);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_neq(effect.soundEffect, SFX_NONE);
  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(gs.currentRow, 1);
  cr_assert_eq(gs.player.shield.value, 4);

  gameStateFree(&gs);
}

Test(turn_flow, full_turn_monster_kill_then_loot) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard shield;
  makeCard(&shield, CARD_TYPE_SHIELD, 5, SLUG_WOODEN_SHIELD);
  placeCard(&gs, 0, 1, &shield);
  GameCard monster;
  makeCard(&monster, CARD_TYPE_MONSTER, 3, SLUG_FOREST);
  placeCard(&gs, 1, 1, &monster);
  Rng rng;
  rng.state = 42;

  playCard(&gs, 0, 1, &rng);
  cr_assert_eq(gs.status, GAME_STATUS_READY);
  cr_assert_eq(gs.currentRow, 1);
  cr_assert_eq(gs.player.health.current, 20);
  cr_assert_eq(gs.player.shield.value, 2);

  gameStateFree(&gs);
}

Test(turn_flow, full_turn_loot_valid_type) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  GameCard monster;
  makeCard(&monster, CARD_TYPE_MONSTER, 3, SLUG_FOREST);
  placeCard(&gs, 1, 1, &monster);
  gs.currentRow = 0;
  gs.currentCol = 1;
  Rng rng;
  rng.state = 42;

  checkMonsterPlay(&gs, &rng);

  CardType lootType = boardGet(&gs.board, 1, 1)->card.cardType;
  cr_assert_neq(lootType, CARD_TYPE_ITEM);
  cr_assert_neq(lootType, CARD_TYPE_PLACE);
  cr_assert_neq(lootType, CARD_TYPE_END_CARD);

  gameStateFree(&gs);
}

Test(turn_flow, full_turn_egg_combo) {
  GameState gs;
  makeGame(&gs, 3, 20, 20);
  pushItem(&gs, CARD_TYPE_DROP, 0, SLUG_MONSTER_EGG);
  pushItem(&gs, CARD_TYPE_DROP, 0, SLUG_MONSTER_EGG);

  GameCard egg;
  makeCard(&egg, CARD_TYPE_DROP, 0, SLUG_MONSTER_EGG);
  placeCard(&gs, 0, 1, &egg);
  Rng rng;
  rng.state = 42;

  CardEffect effect = playCard(&gs, 0, 1, &rng);
  cr_assert_eq(effect.soundEffect, SFX_CHEST);

  cr_assert_eq(gs.player.inventory.items.count, 1);
  cr_assert_str_eq(gs.player.inventory.items.items[0].slug, SLUG_OMELETTE);

  gameStateFree(&gs);
}