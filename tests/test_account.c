// tests/test_account.c — Unit tests for account system
#include "core/components.h"
#include "core/slugs.h"
#include "core/types.h"
#include "logic/account.h"

#include <criterion/criterion.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static void requireSameBag(const SlugArray *a, const SlugArray *b) {
  cr_assert_eq(a->count, b->count);
  for (int i = 0; i < a->count; ++i) {
    cr_assert_str_eq(a->items[i].data, b->items[i].data);
  }
}

Test(account, create_default) {
  Account account = createDefaultAccount();

  cr_assert_eq(account.gold, 0);
  cr_assert_str_eq(account.language, LANG_ENGLISH);
  cr_assert_eq(account.heroes.count, 4);
}

Test(account, default_heroes_spec) {
  Account account = createDefaultAccount();

  cr_assert_str_eq(account.heroes.items[0].slug, HERO_HEADLESS_KNIGHT);
  cr_assert_eq(account.heroes.items[0].locked, false);
  cr_assert_eq(account.heroes.items[0].cost, 0);
  cr_assert_eq(account.heroes.items[0].lifeMax, 15);
  cr_assert_eq(account.heroes.items[0].shield, 0);
  cr_assert_eq(account.heroes.items[0].bag.count, 2);

  cr_assert_str_eq(account.heroes.items[1].slug, HERO_THIEF);
  cr_assert_eq(account.heroes.items[1].locked, true);
  cr_assert_eq(account.heroes.items[1].cost, 50);
  cr_assert_eq(account.heroes.items[1].lifeMax, 12);

  cr_assert_str_eq(account.heroes.items[2].slug, HERO_HARPY);
  cr_assert_eq(account.heroes.items[2].locked, true);
  cr_assert_eq(account.heroes.items[2].cost, 100);

  cr_assert_str_eq(account.heroes.items[3].slug, HERO_WARRIOR);
  cr_assert_eq(account.heroes.items[3].locked, true);
  cr_assert_eq(account.heroes.items[3].cost, 200);
  cr_assert_eq(account.heroes.items[3].shield, 10);

  accountFree(&account);
}

Test(account, unlock_hero_enough_gold) {
  Account account = createDefaultAccount();
  account.gold = 100;

  bool result = unlockHero(&account.heroes.items[1], &account);
  cr_assert_eq(result, true);
  cr_assert_eq(account.heroes.items[1].locked, false);
  cr_assert_eq(account.gold, 50);

  accountFree(&account);
}

Test(account, unlock_hero_exact_gold) {
  Account account = createDefaultAccount();
  account.gold = 50;

  bool result = unlockHero(&account.heroes.items[1], &account);
  cr_assert_eq(result, true);
  cr_assert_eq(account.gold, 0);

  accountFree(&account);
}

Test(account, unlock_hero_insufficient_gold) {
  Account account = createDefaultAccount();
  account.gold = 30;

  bool result = unlockHero(&account.heroes.items[1], &account);
  cr_assert_eq(result, false);
  cr_assert_eq(account.heroes.items[1].locked, true);
  cr_assert_eq(account.gold, 30);

  accountFree(&account);
}

Test(account, unlock_hero_already_unlocked) {
  Account account = createDefaultAccount();
  account.gold = 100;

  bool result = unlockHero(&account.heroes.items[0], &account);
  cr_assert_eq(result, false);
  cr_assert_eq(account.gold, 100);

  accountFree(&account);
}

Test(account, unlock_hero_sequential) {
  Account account = createDefaultAccount();
  account.gold = 350;

  unlockHero(&account.heroes.items[1], &account);
  cr_assert_eq(account.gold, 300);
  unlockHero(&account.heroes.items[2], &account);
  cr_assert_eq(account.gold, 200);
  unlockHero(&account.heroes.items[3], &account);
  cr_assert_eq(account.gold, 0);

  accountFree(&account);
}

Test(account, spend_gold_valid) {
  Account account = createDefaultAccount();
  account.gold = 100;

  cr_assert_eq(spendGold(&account, 30), true);
  cr_assert_eq(account.gold, 70);
  accountFree(&account);
}

Test(account, spend_gold_exact) {
  Account account = createDefaultAccount();
  account.gold = 100;

  cr_assert_eq(spendGold(&account, 100), true);
  cr_assert_eq(account.gold, 0);
  accountFree(&account);
}

Test(account, spend_gold_insufficient) {
  Account account = createDefaultAccount();
  account.gold = 100;

  cr_assert_eq(spendGold(&account, 200), false);
  cr_assert_eq(account.gold, 100);
  accountFree(&account);
}

Test(account, spend_gold_zero) {
  Account account = createDefaultAccount();
  account.gold = 100;

  cr_assert_eq(spendGold(&account, 0), false);
  cr_assert_eq(account.gold, 100);
  accountFree(&account);
}

Test(account, spend_gold_negative) {
  Account account = createDefaultAccount();
  account.gold = 100;

  cr_assert_eq(spendGold(&account, -10), false);
  cr_assert_eq(account.gold, 100);
  accountFree(&account);
}

Test(account, add_gold_positive) {
  Account account = createDefaultAccount();
  addGold(&account, 50);
  cr_assert_eq(account.gold, 50);
  accountFree(&account);
}

Test(account, add_gold_zero) {
  Account account = createDefaultAccount();
  addGold(&account, 0);
  cr_assert_eq(account.gold, 0);
  accountFree(&account);
}

Test(account, add_gold_negative) {
  Account account = createDefaultAccount();
  addGold(&account, -10);
  cr_assert_eq(account.gold, 0);
  accountFree(&account);
}

Test(account, add_gold_accumulates) {
  Account account = createDefaultAccount();
  addGold(&account, 30);
  addGold(&account, 20);
  cr_assert_eq(account.gold, 50);
  accountFree(&account);
}

Test(account, save_load_round_trip_default) {
  Account original = createDefaultAccount();
  original.gold = 250;

  char *json = saveAccount(&original);
  cr_assert_not_null(json);
  Account loaded = loadAccount(json);
  free(json);

  cr_assert_eq(loaded.gold, 250);
  cr_assert_str_eq(loaded.language, LANG_ENGLISH);
  cr_assert_eq(loaded.heroes.count, 4);
  cr_assert_str_eq(loaded.heroes.items[0].slug, original.heroes.items[0].slug);
  cr_assert_eq(loaded.heroes.items[0].locked, original.heroes.items[0].locked);
  cr_assert_eq(loaded.heroes.items[0].lifeMax, original.heroes.items[0].lifeMax);
  cr_assert_eq(loaded.heroes.items[0].shield, original.heroes.items[0].shield);
  requireSameBag(&loaded.heroes.items[0].bag, &original.heroes.items[0].bag);
  cr_assert_str_eq(loaded.heroes.items[1].slug, original.heroes.items[1].slug);
  cr_assert_eq(loaded.heroes.items[1].locked, original.heroes.items[1].locked);
  cr_assert_eq(loaded.heroes.items[1].cost, original.heroes.items[1].cost);

  accountFree(&original);
  accountFree(&loaded);
}

Test(account, save_load_round_trip_modified) {
  Account account = createDefaultAccount();
  account.gold = 500;
  snprintf(account.language, sizeof(account.language), "%s", LANG_FRENCH);
  unlockHero(&account.heroes.items[1], &account);
  account.heroes.items[0].life = 10;
  account.heroes.items[0].gold = 25;

  char *json = saveAccount(&account);
  cr_assert_not_null(json);
  Account loaded = loadAccount(json);
  free(json);

  cr_assert_eq(loaded.gold, 450);
  cr_assert_str_eq(loaded.language, LANG_FRENCH);
  cr_assert_eq(loaded.heroes.items[0].life, 10);
  cr_assert_eq(loaded.heroes.items[0].gold, 25);
  cr_assert_eq(loaded.heroes.items[1].locked, false);

  accountFree(&account);
  accountFree(&loaded);
}

Test(account, save_load_invalid_json_default) {
  Account loaded = loadAccount("not valid json {{{");
  cr_assert_eq(loaded.gold, 0);
  cr_assert_eq(loaded.heroes.count, 4);
  cr_assert_str_eq(loaded.language, LANG_ENGLISH);
  accountFree(&loaded);
}

Test(account, save_load_empty_json_default) {
  Account loaded = loadAccount("");
  cr_assert_eq(loaded.gold, 0);
  cr_assert_eq(loaded.heroes.count, 4);
  accountFree(&loaded);
}