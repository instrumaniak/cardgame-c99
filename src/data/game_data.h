// src/data/game_data.h — JSON data loading and registry types
// Data layer: no raylib includes
#ifndef CARDGAME_DATA_GAME_DATA_H
#define CARDGAME_DATA_GAME_DATA_H

#include "core/types.h"
#include "uthash.h"

typedef struct {
  char slug[64];
  CardType type;
  int value;
  char name[128];
  char description[256];
  int spriteX, spriteY, spriteW, spriteH;
} CardEntry;

typedef struct {
  int value;
  char name[128];
  char description[256];
  int spriteX, spriteY, spriteW, spriteH;
} MonsterEntry;

typedef struct {
  char slug[64];
  char name[128];
  char description[256];
  bool allowMultiple;
  int spriteX, spriteY, spriteW, spriteH;
} ItemEntry;

typedef struct {
  char slug[64];
  char name[128];
  char description[256];
  int lifeMax;
  int shield;
  int cost;
  bool locked;
  SlugArray startingItems;
  int spriteX, spriteY;
} HeroData;

typedef struct {
  HeroData *items;
  int count;
  int capacity;
} HeroDataArray;

typedef struct {
  int rows;
  int monsterRate, shieldRate, healRate, goldRate, itemRate;
  int nbCardsByRow[16];
  int monsterValues[32];
  int nbCardsCount;
  int monsterValuesCount;
} LevelData;

typedef struct {
  char slug[64];
  char name[128];
  int level;
} BiomeData;

// Card registry (uthash: type -> (value -> CardEntry))
typedef struct {
  int value;
  CardEntry entry;
  UT_hash_handle hh;
} CardValueEntry;

typedef struct {
  int type;
  CardValueEntry *values;
  UT_hash_handle hh;
} CardTypeEntry;

typedef struct {
  int value;
  MonsterEntry entry;
  UT_hash_handle hh;
} MonsterValueEntry;

typedef struct {
  char biome[64];
  MonsterValueEntry *values;
  UT_hash_handle hh;
} MonsterBiomeEntry;

typedef struct {
  CardTypeEntry *byTypeValue;
  MonsterBiomeEntry *monsters;
} CardRegistry;

// Item registry (uthash: slug -> ItemEntry)
typedef struct {
  char slug[64];
  ItemEntry entry;
  UT_hash_handle hh;
} ItemRegistryEntry;

typedef struct {
  ItemRegistryEntry *bySlug;
} ItemRegistry;

// Hero registry (uthash: slug -> HeroData)
typedef struct {
  char slug[64];
  HeroData data;
  UT_hash_handle hh;
} HeroRegistryEntry;

typedef struct {
  HeroRegistryEntry *bySlug;
} HeroRegistry;

// Level registry (dynamic array)
typedef struct {
  LevelData *items;
  int count;
  int capacity;
} LevelRegistry;

// Biome registry (uthash: slug -> BiomeData)
typedef struct {
  char slug[64];
  BiomeData data;
  UT_hash_handle hh;
} BiomeRegistryEntry;

typedef struct {
  BiomeRegistryEntry *bySlug;
} BiomeRegistry;

typedef struct {
  CardRegistry cards;
  ItemRegistry items;
  HeroRegistry heroes;
  LevelRegistry levels;
  BiomeRegistry biomes;
} AllRegistries;

// Reads a file into a heap-allocated string (caller frees). NULL on failure.
char *readFile(const char *path);

// Registry functions
void cardRegistryLoadFromJson(CardRegistry *reg, const char *jsonStr);
GameCard cardRegistryGetCard(const CardRegistry *reg, CardType type, int value);
GameCard cardRegistryGetMonster(const CardRegistry *reg, const char *biome, int value);
bool cardRegistryHasCard(const CardRegistry *reg, CardType type, int value);
bool cardRegistryHasMonster(const CardRegistry *reg, const char *biome, int value);

void itemRegistryLoadFromJson(ItemRegistry *reg, const char *jsonStr);
GameCard itemRegistryGetItem(const ItemRegistry *reg, const char *slug);
bool itemRegistryHasItem(const ItemRegistry *reg, const char *slug);

void heroRegistryLoadFromJson(HeroRegistry *reg, const char *jsonStr);
void heroRegistryFree(HeroRegistry *reg);
HeroData heroRegistryGetHero(const HeroRegistry *reg, const char *slug);
void heroRegistryAllHeroes(const HeroRegistry *reg, HeroDataArray *out);
void heroDataArrayFree(HeroDataArray *arr);
bool heroRegistryHasHero(const HeroRegistry *reg, const char *slug);

void levelRegistryLoadFromJson(LevelRegistry *reg, const char *jsonStr);
LevelData levelRegistryGetLevel(const LevelRegistry *reg, int level);

void biomeRegistryLoadFromJson(BiomeRegistry *reg, const char *jsonStr);
BiomeData biomeRegistryGetBiome(const BiomeRegistry *reg, const char *slug);
void biomeRegistryGetBiomesForLevel(const BiomeRegistry *reg, int level, SlugArray *out);

AllRegistries loadAllRegistries(void);

void enrichBoard(Board *board, const CardRegistry *cards, const ItemRegistry *items);

// Frees all heap memory owned by the registries
void freeAllRegistries(AllRegistries *regs);

#endif // CARDGAME_DATA_GAME_DATA_H