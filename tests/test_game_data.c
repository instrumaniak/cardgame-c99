// tests/test_game_data.c — Unit tests for JSON data loading
#include "core/components.h"
#include "core/types.h"
#include "data/game_data.h"

#include <criterion/criterion.h>

#include <string.h>

static AllRegistries makeRegistries(void) {
  return loadAllRegistries();
}

Test(game_data, card_registry_shields) {
  AllRegistries regs = makeRegistries();

  GameCard c1 = cardRegistryGetCard(&regs.cards, CARD_TYPE_SHIELD, 1);
  cr_assert_str_eq(c1.slug, "wooden-shield");
  cr_assert_eq(c1.value, 1);
  cr_assert_str_eq(c1.name, "Wooden Shield");
  cr_assert_eq(c1.spriteW, 32);

  GameCard c2 = cardRegistryGetCard(&regs.cards, CARD_TYPE_SHIELD, 2);
  cr_assert_str_eq(c2.slug, "wooden-shield");
  cr_assert_eq(c2.value, 2);

  GameCard c7 = cardRegistryGetCard(&regs.cards, CARD_TYPE_SHIELD, 7);
  cr_assert_str_eq(c7.slug, "reinforced-shield");
  cr_assert_eq(c7.value, 7);
  cr_assert_str_eq(c7.name, "Reinforced Shield");

  GameCard c9 = cardRegistryGetCard(&regs.cards, CARD_TYPE_SHIELD, 9);
  cr_assert_str_eq(c9.slug, "legendary-shield");
  cr_assert_eq(c9.value, 9);

  for (int v = 1; v <= 9; ++v) {
    cr_assert(cardRegistryHasCard(&regs.cards, CARD_TYPE_SHIELD, v));
  }

  freeAllRegistries(&regs);
}

Test(game_data, card_registry_heals) {
  AllRegistries regs = makeRegistries();

  GameCard c1 = cardRegistryGetCard(&regs.cards, CARD_TYPE_HEAL, 1);
  cr_assert_str_eq(c1.slug, "minor-healing-potion");
  cr_assert_eq(c1.value, 1);

  GameCard c7 = cardRegistryGetCard(&regs.cards, CARD_TYPE_HEAL, 7);
  cr_assert_str_eq(c7.slug, "major-healing-potion");
  cr_assert_eq(c7.value, 7);

  GameCard c9 = cardRegistryGetCard(&regs.cards, CARD_TYPE_HEAL, 9);
  cr_assert_str_eq(c9.slug, "holy-healing-potion");
  cr_assert_eq(c9.value, 9);

  for (int v = 1; v <= 9; ++v) {
    cr_assert(cardRegistryHasCard(&regs.cards, CARD_TYPE_HEAL, v));
  }

  freeAllRegistries(&regs);
}

Test(game_data, card_registry_golds) {
  AllRegistries regs = makeRegistries();

  GameCard c1 = cardRegistryGetCard(&regs.cards, CARD_TYPE_GOLD, 1);
  cr_assert_str_eq(c1.slug, "one-coin");
  cr_assert_eq(c1.value, 1);

  GameCard c7 = cardRegistryGetCard(&regs.cards, CARD_TYPE_GOLD, 7);
  cr_assert_str_eq(c7.slug, "many-coins");
  cr_assert_eq(c7.value, 7);

  GameCard c9 = cardRegistryGetCard(&regs.cards, CARD_TYPE_GOLD, 9);
  cr_assert_str_eq(c9.slug, "lot-of-coins");
  cr_assert_eq(c9.value, 9);

  for (int v = 1; v <= 9; ++v) {
    cr_assert(cardRegistryHasCard(&regs.cards, CARD_TYPE_GOLD, v));
  }

  freeAllRegistries(&regs);
}

Test(game_data, card_registry_monsters) {
  AllRegistries regs = makeRegistries();

  GameCard c = cardRegistryGetMonster(&regs.cards, "forest", 5);
  cr_assert_eq(c.value, 5);
  cr_assert_str_eq(c.name, "Forest Monster 5");
  cr_assert_eq(c.spriteW, 168);
  cr_assert_eq(c.spriteH, 171);

  GameCard a = cardRegistryGetMonster(&regs.cards, "abyss", 10);
  cr_assert_eq(a.value, 10);
  cr_assert_str_eq(a.name, "Abyss Monster 10");

  GameCard u = cardRegistryGetMonster(&regs.cards, "underworld", 14);
  cr_assert_eq(u.value, 14);
  cr_assert_str_eq(u.name, "Underworld Monster 14");

  cr_assert(cardRegistryHasMonster(&regs.cards, "forest", 5));
  cr_assert(!cardRegistryHasMonster(&regs.cards, "forest", 0));
  cr_assert(!cardRegistryHasMonster(&regs.cards, "nonexistent", 5));

  freeAllRegistries(&regs);
}

Test(game_data, item_registry_load) {
  AllRegistries regs = makeRegistries();

  cr_assert(itemRegistryHasItem(&regs.items, "apple"));
  GameCard apple = itemRegistryGetItem(&regs.items, "apple");
  cr_assert_str_eq(apple.name, "Apple");
  cr_assert_str_eq(apple.description, "+10 HP on level change");
  cr_assert_eq(apple.spriteW, 32);

  GameCard cloak = itemRegistryGetItem(&regs.items, "invisibility-cloak");
  cr_assert_str_eq(cloak.name, "Invisibility Cloak");

  GameCard eye = itemRegistryGetItem(&regs.items, "monster-eye");
  cr_assert_str_eq(eye.name, "Monster Eye");

  const char *expected[25] = {
    "apple",
    "dragon-wing",
    "monster-skull",
    "carrot",
    "fossil",
    "ring-of-vitality",
    "ring-of-protection",
    "ring-of-courage",
    "ring-of-greed",
    "cursed-shield",
    "ruby",
    "emerald",
    "amethyst",
    "monster-egg",
    "invisibility-cloak",
    "monster-eye",
    "map",
    "horn",
    "scales",
    "omelette",
    "athelas",
    "raw-meat",
    "rotten-meat",
    "rusty-shield",
    "shiny-shield"
  };
  int count = 0;
  for (int i = 0; i < 25; ++i) {
    if (itemRegistryHasItem(&regs.items, expected[i])) {
      count++;
    }
  }
  cr_assert_eq(count, 25);

  freeAllRegistries(&regs);
}

Test(game_data, hero_registry_load) {
  AllRegistries regs = makeRegistries();

  cr_assert(heroRegistryHasHero(&regs.heroes, "headless-knight"));
  HeroData h = heroRegistryGetHero(&regs.heroes, "headless-knight");
  cr_assert_str_eq(h.name, "Headless Knight");
  cr_assert_eq(h.lifeMax, 15);
  cr_assert_eq(h.shield, 0);
  cr_assert_eq(h.cost, 0);
  cr_assert(!h.locked);
  cr_assert_eq(h.startingItems.count, 2);
  cr_assert_str_eq(h.startingItems.items[0].data, "map");
  cr_assert_str_eq(h.startingItems.items[1].data, "apple");
  slugArrayFree(&h.startingItems);

  HeroData w = heroRegistryGetHero(&regs.heroes, "warrior");
  cr_assert_str_eq(w.name, "Warrior");
  cr_assert_eq(w.shield, 10);
  cr_assert_eq(w.startingItems.count, 2);
  cr_assert_str_eq(w.startingItems.items[0].data, "shiny-shield");
  cr_assert_str_eq(w.startingItems.items[1].data, "emerald");
  cr_assert(!w.locked);
  slugArrayFree(&w.startingItems);

  HeroData t = heroRegistryGetHero(&regs.heroes, "thief");
  cr_assert_eq(t.cost, 50);
  cr_assert_eq(t.startingItems.count, 2);
  cr_assert_str_eq(t.startingItems.items[0].data, "invisibility-cloak");
  cr_assert_str_eq(t.startingItems.items[1].data, "monster-eye");
  slugArrayFree(&t.startingItems);

  HeroData dk = heroRegistryGetHero(&regs.heroes, "dark-knight");
  cr_assert(dk.locked);
  slugArrayFree(&dk.startingItems);
  HeroData mg = heroRegistryGetHero(&regs.heroes, "mage");
  cr_assert(mg.locked);
  slugArrayFree(&mg.startingItems);
  HeroData sp = heroRegistryGetHero(&regs.heroes, "spirit");
  cr_assert(sp.locked);
  slugArrayFree(&sp.startingItems);
  HeroData an = heroRegistryGetHero(&regs.heroes, "anubis");
  cr_assert(an.locked);
  slugArrayFree(&an.startingItems);

  HeroDataArray all;
  memset(&all, 0, sizeof(all));
  heroRegistryAllHeroes(&regs.heroes, &all);
  cr_assert_eq(all.count, 8);
  heroDataArrayFree(&all);

  freeAllRegistries(&regs);
}

Test(game_data, level_registry_load) {
  AllRegistries regs = makeRegistries();

  LevelData l1 = levelRegistryGetLevel(&regs.levels, 1);
  cr_assert_eq(l1.rows, 15);
  cr_assert_eq(l1.monsterRate, 100);
  cr_assert_eq(l1.healRate, 33);
  cr_assert_eq(l1.itemRate, 1);

  LevelData l4 = levelRegistryGetLevel(&regs.levels, 4);
  cr_assert_eq(l4.monsterValuesCount, 8);
  cr_assert_eq(l4.monsterValues[1], 9);
  cr_assert_eq(l4.monsterValues[8], 11);

  LevelData l6 = levelRegistryGetLevel(&regs.levels, 6);
  cr_assert_eq(l6.monsterValuesCount, 9);
  cr_assert_eq(l6.monsterValues[5], 10);
  cr_assert_eq(l6.monsterValues[13], 10);

  freeAllRegistries(&regs);
}

Test(game_data, biome_registry_load) {
  AllRegistries regs = makeRegistries();

  BiomeData b = biomeRegistryGetBiome(&regs.biomes, "forest");
  cr_assert_str_eq(b.name, "Forest");
  cr_assert_eq(b.level, 1);

  BiomeData a = biomeRegistryGetBiome(&regs.biomes, "abyss");
  cr_assert_eq(a.level, 2);

  BiomeData u = biomeRegistryGetBiome(&regs.biomes, "underworld");
  cr_assert_eq(u.level, 3);

  SlugArray level1;
  slugArrayInit(&level1);
  biomeRegistryGetBiomesForLevel(&regs.biomes, 1, &level1);
  cr_assert_eq(level1.count, 4);
  slugArrayFree(&level1);

  SlugArray level2;
  slugArrayInit(&level2);
  biomeRegistryGetBiomesForLevel(&regs.biomes, 2, &level2);
  cr_assert_eq(level2.count, 1);
  cr_assert_str_eq(level2.items[0].data, "abyss");
  slugArrayFree(&level2);

  freeAllRegistries(&regs);
}

Test(game_data, load_all_registries) {
  AllRegistries regs = makeRegistries();
  cr_assert(cardRegistryHasCard(&regs.cards, CARD_TYPE_SHIELD, 7));
  cr_assert(itemRegistryHasItem(&regs.items, "apple"));
  cr_assert(heroRegistryHasHero(&regs.heroes, "warrior"));
  freeAllRegistries(&regs);
}

Test(game_data, missing_json_returns_defaults_card) {
  AllRegistries regs;
  memset(&regs, 0, sizeof(regs));
  cardRegistryLoadFromJson(&regs.cards, "");

  GameCard c = cardRegistryGetCard(&regs.cards, CARD_TYPE_SHIELD, 5);
  cr_assert_eq(c.value, 5);
  cr_assert_str_empty(c.slug);

  freeAllRegistries(&regs);
}

Test(game_data, missing_json_returns_defaults_hero) {
  AllRegistries regs;
  memset(&regs, 0, sizeof(regs));
  heroRegistryLoadFromJson(&regs.heroes, "");

  HeroData h = heroRegistryGetHero(&regs.heroes, "warrior");
  cr_assert_str_eq(h.slug, "warrior");
  cr_assert_str_eq(h.name, "warrior");
  cr_assert(h.locked);
  slugArrayFree(&h.startingItems);

  freeAllRegistries(&regs);
}