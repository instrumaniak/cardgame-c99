// src/core/types.h — Core enums and data structs
#ifndef CARDGAME_CORE_TYPES_H
#define CARDGAME_CORE_TYPES_H

#include "raylib.h"

#include <stdbool.h>
#include <stdint.h>

// Forward declarations (C99 requires types declared before use)
typedef struct GameCard GameCard;

// Screen identifiers
typedef enum {
  SCREEN_ID_HOME = 0,
  SCREEN_ID_GAME,
  SCREEN_ID_WIN,
  SCREEN_ID_LOSE,
} ScreenID;

// Game status
typedef enum {
  GAME_STATUS_NOT_STARTED = 0,
  GAME_STATUS_NOT_READY,
  GAME_STATUS_READY,
  GAME_STATUS_HERO_DROP,
  GAME_STATUS_MONSTER_ATTACK,
  GAME_STATUS_WIN,
  GAME_STATUS_LOSE,
} GameStatus;

// Card types
typedef enum {
  CARD_TYPE_MONSTER = 0,
  CARD_TYPE_SHIELD,
  CARD_TYPE_HEAL,
  CARD_TYPE_GOLD,
  CARD_TYPE_ITEM,
  CARD_TYPE_DROP,
  CARD_TYPE_PLACE,
  CARD_TYPE_BIOME,
  CARD_TYPE_END_CARD,
} CardType;

// Biomes
typedef enum {
  BIOME_FOREST = 0,
  BIOME_CAVE,
  BIOME_ENCHANTED_LANDS,
  BIOME_DESERT,
  BIOME_ABYSS,
  BIOME_UNDERWORLD,
} Biome;

// Visual effect types
typedef enum {
  EFFECT_TYPE_DAMAGE_FLASH = 0,
  EFFECT_TYPE_HEAL_SPARKLE,
  EFFECT_TYPE_CARD_FLIP,
  EFFECT_TYPE_GOLD_COIN,
  EFFECT_TYPE_FOG_FADE,
  EFFECT_TYPE_SCREEN_SHAKE,
} EffectType;

// Sound effects (SFX_NONE must be 0 so zero-init CardEffect is silent)
typedef enum {
  SFX_NONE = 0,
  SFX_HIT,
  SFX_SHIELD,
  SFX_EQUIP,
  SFX_DEAL_CARD,
  SFX_CHEST,
  SFX_COINS,
  SFX_LOSE,
  SFX_WIN,
} Sfx;

// Deterministic RNG (replaces std::mt19937)
typedef struct {
  uint32_t state;
} Rng;

// Fixed-size string buffers (replace std::string fields)
typedef struct {
  char data[64];
} Slug;

typedef struct {
  char data[128];
} Name;

typedef struct {
  char data[256];
} Description;

// Dynamic arrays (replace std::vector)
typedef struct {
  GameCard *items;
  int count;
  int capacity;
} CardArray;

typedef struct {
  Slug *items;
  int count;
  int capacity;
} SlugArray;

typedef struct {
  int *items;
  int count;
  int capacity;
} IntArray;

// Card data structure
struct GameCard {
  char slug[64];
  CardType cardType;
  int value;
  char name[128];
  char description[256];
  int spriteX;
  int spriteY;
  int spriteW;
  int spriteH;
};

// Hero data structure
typedef struct {
  char slug[64];
  char name[128];
  char description[256];
  int lifeMax;
  int shield;
  int cost;
  SlugArray startingItems;
  int spriteX;
  int spriteY;
  bool locked;
} GameHero;

// Level configuration
typedef struct {
  int rows;
  int cardsPerRow[3];
  int monsterRate;
  int shieldRate;
  int healRate;
  int goldRate;
  int itemRate;
  IntArray monsterValues;
} LevelConfig;

// Card effect result
typedef struct {
  int damage;
  int healed;
  int goldEarned;
  int shieldGained;
  char message[256];
  Sfx soundEffect;
} CardEffect;

// Button
typedef struct {
  Rectangle bounds;
  char text[128];
  bool hovered;
  char textureKey[64];
} Button;

// Hero save state
typedef struct {
  char slug[64];
  bool locked;
  int life;
  int lifeMax;
  int shield;
  int gold;
  SlugArray bag;
  int cost;
} HeroSave;

typedef struct {
  HeroSave *items;
  int count;
  int capacity;
} HeroSaveArray;

// Account
typedef struct {
  int gold;
  HeroSaveArray heroes;
  char language[8];
} Account;

// Animation state
typedef struct {
  float t;
  float duration;
  bool loop;
} AnimState;

// Reusable data structs (entity composition)
typedef struct {
  int current;
  int max;
} HealthData;

typedef struct {
  int value;
} ShieldData;

typedef struct {
  int amount;
} GoldData;

typedef struct {
  CardArray items;
  int capacity;
} InventoryData;

typedef struct {
  int row;
  int col;
} PositionData;

// Board slot
typedef struct {
  GameCard card;
  bool revealed;
  bool consumed;
} CardSlot;

typedef struct {
  CardSlot *items;
  int count;
  int capacity;
} SlotArray;

// 2D board (replace std::vector<std::vector<CardSlot>>)
typedef struct {
  SlotArray *rows;
  int count;
  int capacity;
} Board;

// Visual effect
typedef struct {
  EffectType type;
  AnimState anim;
  float x;
  float y;
  float value;
} VisualEffect;

typedef struct {
  VisualEffect *items;
  int count;
  int capacity;
} VisualEffectArray;

typedef struct {
  GameHero *items;
  int count;
  int capacity;
} HeroArray;

// Player state
typedef struct {
  HealthData health;
  ShieldData shield;
  GoldData gold;
  InventoryData inventory;
  char heroSlug[64];
  bool athelasUsed;
} PlayerState;

// Game state
typedef struct {
  PlayerState player;
  Board board;
  GameStatus status;
  int currentLevel;
  int currentRow;
  int currentCol;
  int goldEarned;
  SlugArray visitedBiomes;
  char currentBiome[64];
  bool inChest;
  int chestRowsRemaining;
  char chestType[64];
  VisualEffectArray effects;
} GameState;

#endif // CARDGAME_CORE_TYPES_H