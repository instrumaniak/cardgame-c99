// src/logic/account.c — Account save/load, hero unlock, gold economy implementations
#include "logic/account.h"

#include "core/json_keys.h"
#include "core/components.h"
#include "core/slugs.h"

#include <cjson/cJSON.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static cJSON *heroToJson(const HeroSave *hero) {
  cJSON *j = cJSON_CreateObject();
  cJSON_AddStringToObject(j, JSON_KEY_SLUG, hero->slug);
  cJSON_AddBoolToObject(j, JSON_KEY_LOCKED, hero->locked);
  cJSON_AddNumberToObject(j, JSON_KEY_LIFE, hero->life);
  cJSON_AddNumberToObject(j, JSON_KEY_LIFE_MAX, hero->lifeMax);
  cJSON_AddNumberToObject(j, JSON_KEY_SHIELD, hero->shield);
  cJSON_AddNumberToObject(j, JSON_KEY_GOLD, hero->gold);

  cJSON *bag = cJSON_AddArrayToObject(j, JSON_KEY_BAG);
  for (int i = 0; i < hero->bag.count; ++i) {
    cJSON_AddItemToArray(bag, cJSON_CreateString(hero->bag.items[i].data));
  }

  cJSON_AddNumberToObject(j, JSON_KEY_COST, hero->cost);
  return j;
}

static void jsonToHero(const cJSON *j, HeroSave *hero) {
  memset(hero, 0, sizeof(HeroSave));
  const cJSON *item;

  item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_SLUG);
  if (cJSON_IsString(item)) {
    snprintf(hero->slug, sizeof(hero->slug), "%s", item->valuestring);
  }
  item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_LOCKED);
  hero->locked = cJSON_IsBool(item) ? cJSON_IsTrue(item) : true;
  item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_LIFE);
  if (cJSON_IsNumber(item)) {
    hero->life = item->valueint;
  }
  item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_LIFE_MAX);
  if (cJSON_IsNumber(item)) {
    hero->lifeMax = item->valueint;
  }
  item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_SHIELD);
  if (cJSON_IsNumber(item)) {
    hero->shield = item->valueint;
  }
  item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_GOLD);
  if (cJSON_IsNumber(item)) {
    hero->gold = item->valueint;
  }
  item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_BAG);
  if (cJSON_IsArray(item)) {
    int n = cJSON_GetArraySize(item);
    for (int i = 0; i < n; ++i) {
      const cJSON *e = cJSON_GetArrayItem(item, i);
      if (cJSON_IsString(e)) {
        slugArrayPush(&hero->bag, e->valuestring);
      }
    }
  }
  item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_COST);
  if (cJSON_IsNumber(item)) {
    hero->cost = item->valueint;
  }
}

Account createDefaultAccount(void) {
  Account account;
  memset(&account, 0, sizeof(account));
  account.gold = 0;
  snprintf(account.language, sizeof(account.language), "%s", LANG_ENGLISH);

  struct HeroSpec {
    const char *slug;
    int lifeMax;
    int shield;
    int cost;
    bool locked;
    const char *bag[2];
    int bagCount;
  };

  static const struct HeroSpec specs[4] = {
    {HERO_HEADLESS_KNIGHT, 15, 0, 0, false, {SLUG_MAP, SLUG_APPLE}, 2},
    {HERO_THIEF, 12, 0, 50, true, {SLUG_INVISIBILITY_CLOAK, SLUG_MONSTER_EYE}, 2},
    {HERO_HARPY, 15, 0, 100, true, {SLUG_RING_OF_VITALITY, NULL}, 1},
    {HERO_WARRIOR, 10, 10, 200, true, {SLUG_SHINY_SHIELD, SLUG_EMERALD}, 2},
  };

  for (int i = 0; i < 4; ++i) {
    HeroSave h;
    memset(&h, 0, sizeof(h));
    snprintf(h.slug, sizeof(h.slug), "%s", specs[i].slug);
    h.lifeMax = specs[i].lifeMax;
    h.life = specs[i].lifeMax;
    h.shield = specs[i].shield;
    h.cost = specs[i].cost;
    h.locked = specs[i].locked;
    h.gold = 0;
    slugArrayInit(&h.bag);
    for (int b = 0; b < specs[i].bagCount; ++b) {
      slugArrayPush(&h.bag, specs[i].bag[b]);
    }
    heroSaveArrayPush(&account.heroes, h);
  }

  return account;
}

char *saveAccount(const Account *account) {
  cJSON *j = cJSON_CreateObject();
  cJSON_AddNumberToObject(j, JSON_KEY_GOLD, account->gold);

  cJSON *config = cJSON_CreateObject();
  cJSON_AddStringToObject(config, JSON_KEY_LANG, account->language);
  cJSON_AddItemToObject(j, JSON_KEY_CONFIG, config);

  cJSON *collection = cJSON_CreateObject();
  cJSON *heroesArr = cJSON_CreateArray();
  for (int i = 0; i < account->heroes.count; ++i) {
    cJSON_AddItemToArray(heroesArr, heroToJson(&account->heroes.items[i]));
  }
  cJSON_AddItemToObject(collection, JSON_KEY_HEROES, heroesArr);
  cJSON_AddItemToObject(collection, JSON_KEY_CARDS, cJSON_CreateArray());
  cJSON_AddItemToObject(j, JSON_KEY_COLLECTION, collection);

  char *out = cJSON_Print(j);
  cJSON_Delete(j);
  return out;
}

Account loadAccount(const char *jsonStr) {
  Account account;
  memset(&account, 0, sizeof(account));
  heroSaveArrayInit(&account.heroes);

  cJSON *j = cJSON_Parse(jsonStr);
  if (j == NULL) {
    Account def = createDefaultAccount();
    heroSaveArrayFree(&account.heroes);
    return def;
  }

  const cJSON *item = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_GOLD);
  account.gold = cJSON_IsNumber(item) ? item->valueint : 0;

  const cJSON *config = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_CONFIG);
  snprintf(account.language, sizeof(account.language), "%s", LANG_ENGLISH);
  if (cJSON_IsObject(config)) {
    const cJSON *lang = cJSON_GetObjectItemCaseSensitive(config, JSON_KEY_LANG);
    if (cJSON_IsString(lang)) {
      snprintf(account.language, sizeof(account.language), "%s", lang->valuestring);
    }
  }

  const cJSON *collection = cJSON_GetObjectItemCaseSensitive(j, JSON_KEY_COLLECTION);
  if (cJSON_IsObject(collection)) {
    const cJSON *heroes = cJSON_GetObjectItemCaseSensitive(collection, JSON_KEY_HEROES);
    if (cJSON_IsArray(heroes)) {
      int n = cJSON_GetArraySize(heroes);
      for (int i = 0; i < n; ++i) {
        const cJSON *h = cJSON_GetArrayItem(heroes, i);
        HeroSave hero;
        slugArrayInit(&hero.bag);
        jsonToHero(h, &hero);
        heroSaveArrayPush(&account.heroes, hero);
      }
    }
  }

  cJSON_Delete(j);
  return account;
}

bool unlockHero(HeroSave *hero, Account *account) {
  if (!hero->locked) {
    return false;
  }
  if (hero->cost > account->gold) {
    return false;
  }
  account->gold -= hero->cost;
  hero->locked = false;
  return true;
}

bool spendGold(Account *account, int amount) {
  if (amount <= 0 || amount > account->gold) {
    return false;
  }
  account->gold -= amount;
  return true;
}

void addGold(Account *account, int amount) {
  if (amount > 0) {
    account->gold += amount;
  }
}