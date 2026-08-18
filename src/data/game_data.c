// src/data/game_data.c — JSON data loading and registry implementations
// Data layer: no raylib includes
#include "data/game_data.h"

#include "core/slugs.h"
#include "core/components.h"

#include <cjson/cJSON.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *readFile(const char *path) {
  FILE *f = fopen(path, "rb");
  if (f == NULL) {
    return NULL;
  }
  fseek(f, 0, SEEK_END);
  long size = ftell(f);
  if (size < 0) {
    fclose(f);
    return NULL;
  }
  rewind(f);
  char *buf = (char *)malloc((size_t)size + 1);
  if (buf == NULL) {
    fclose(f);
    return NULL;
  }
  size_t read = fread(buf, 1, (size_t)size, f);
  buf[read] = '\0';
  fclose(f);
  return buf;
}

static CardType cardTypeFromString(const char *s) {
  if (strcmp(s, "monster") == 0 || strcmp(s, "monsters") == 0) {
    return CARD_TYPE_MONSTER;
  }
  if (strcmp(s, "shield") == 0 || strcmp(s, "shields") == 0) {
    return CARD_TYPE_SHIELD;
  }
  if (strcmp(s, "heal") == 0 || strcmp(s, "heals") == 0) {
    return CARD_TYPE_HEAL;
  }
  if (strcmp(s, "gold") == 0 || strcmp(s, "golds") == 0) {
    return CARD_TYPE_GOLD;
  }
  if (strcmp(s, "item") == 0 || strcmp(s, "items") == 0) {
    return CARD_TYPE_ITEM;
  }
  if (strcmp(s, "drop") == 0 || strcmp(s, "drops") == 0) {
    return CARD_TYPE_DROP;
  }
  if (strcmp(s, "place") == 0 || strcmp(s, "places") == 0) {
    return CARD_TYPE_PLACE;
  }
  if (strcmp(s, "biome") == 0 || strcmp(s, "biomes") == 0) {
    return CARD_TYPE_BIOME;
  }
  if (strcmp(s, "end") == 0) {
    return CARD_TYPE_END_CARD;
  }
  return CARD_TYPE_ITEM;
}

static void parseCardEntry(const cJSON *obj, CardEntry *out) {
  memset(out, 0, sizeof(CardEntry));
  const cJSON *item = cJSON_GetObjectItemCaseSensitive(obj, "slug");
  if (cJSON_IsString(item)) {
    snprintf(out->slug, sizeof(out->slug), "%s", item->valuestring);
  }
  out->type = cardTypeFromString(
    cJSON_GetObjectItemCaseSensitive(obj, "type")
      ? cJSON_GetObjectItemCaseSensitive(obj, "type")->valuestring
      : ""
  );
  item = cJSON_GetObjectItemCaseSensitive(obj, "value");
  out->value = cJSON_IsNumber(item) ? item->valueint : 0;
  item = cJSON_GetObjectItemCaseSensitive(obj, "name");
  if (cJSON_IsString(item)) {
    snprintf(out->name, sizeof(out->name), "%s", item->valuestring);
  }
  item = cJSON_GetObjectItemCaseSensitive(obj, "description");
  if (cJSON_IsString(item)) {
    snprintf(out->description, sizeof(out->description), "%s", item->valuestring);
  }
  const cJSON *sp = cJSON_GetObjectItemCaseSensitive(obj, "sprite");
  if (cJSON_IsObject(sp)) {
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(sp, "x");
    out->spriteX = cJSON_IsNumber(v) ? v->valueint : 0;
    v = cJSON_GetObjectItemCaseSensitive(sp, "y");
    out->spriteY = cJSON_IsNumber(v) ? v->valueint : 0;
    v = cJSON_GetObjectItemCaseSensitive(sp, "w");
    out->spriteW = cJSON_IsNumber(v) ? v->valueint : 0;
    v = cJSON_GetObjectItemCaseSensitive(sp, "h");
    out->spriteH = cJSON_IsNumber(v) ? v->valueint : 0;
  }
}

static void parseMonsterEntry(const cJSON *obj, MonsterEntry *out) {
  memset(out, 0, sizeof(MonsterEntry));
  const cJSON *item = cJSON_GetObjectItemCaseSensitive(obj, "value");
  out->value = cJSON_IsNumber(item) ? item->valueint : 0;
  item = cJSON_GetObjectItemCaseSensitive(obj, "name");
  if (cJSON_IsString(item)) {
    snprintf(out->name, sizeof(out->name), "%s", item->valuestring);
  }
  item = cJSON_GetObjectItemCaseSensitive(obj, "description");
  if (cJSON_IsString(item)) {
    snprintf(out->description, sizeof(out->description), "%s", item->valuestring);
  }
  const cJSON *sp = cJSON_GetObjectItemCaseSensitive(obj, "sprite");
  if (cJSON_IsObject(sp)) {
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(sp, "x");
    out->spriteX = cJSON_IsNumber(v) ? v->valueint : 0;
    v = cJSON_GetObjectItemCaseSensitive(sp, "y");
    out->spriteY = cJSON_IsNumber(v) ? v->valueint : 0;
    v = cJSON_GetObjectItemCaseSensitive(sp, "w");
    out->spriteW = cJSON_IsNumber(v) ? v->valueint : 0;
    v = cJSON_GetObjectItemCaseSensitive(sp, "h");
    out->spriteH = cJSON_IsNumber(v) ? v->valueint : 0;
  }
}

void cardRegistryLoadFromJson(CardRegistry *reg, const char *jsonStr) {
  memset(reg, 0, sizeof(CardRegistry));
  if (jsonStr == NULL) {
    return;
  }
  cJSON *j = cJSON_Parse(jsonStr);
  if (j == NULL) {
    return;
  }

  for (const cJSON *entry = j->child; entry != NULL; entry = entry->next) {
    const char *typeStr = entry->string;
    if (strcmp(typeStr, "monsters") == 0) {
      // Object: biome -> [monster entries]
      for (const cJSON *biomeItem = entry->child; biomeItem != NULL; biomeItem = biomeItem->next) {
        const char *biome = biomeItem->string;
        for (const cJSON *e = biomeItem->child; e != NULL; e = e->next) {
          MonsterEntry me;
          parseMonsterEntry(e, &me);
          MonsterBiomeEntry *bEntry = NULL;
          HASH_FIND_STR(reg->monsters, biome, bEntry);
          if (bEntry == NULL) {
            bEntry = (MonsterBiomeEntry *)malloc(sizeof(MonsterBiomeEntry));
            memset(bEntry, 0, sizeof(MonsterBiomeEntry));
            snprintf(bEntry->biome, sizeof(bEntry->biome), "%s", biome);
            bEntry->values = NULL;
            HASH_ADD_STR(reg->monsters, biome, bEntry);
          }
          MonsterValueEntry *vEntry = (MonsterValueEntry *)malloc(sizeof(MonsterValueEntry));
          vEntry->value = me.value;
          vEntry->entry = me;
          HASH_ADD_INT(bEntry->values, value, vEntry);
        }
      }
    } else if (
      strcmp(typeStr, "shields") == 0 || strcmp(typeStr, "heals") == 0 ||
      strcmp(typeStr, "golds") == 0
    ) {
      CardType ct = cardTypeFromString(typeStr);
      for (const cJSON *e = entry->child; e != NULL; e = e->next) {
        CardEntry ce;
        parseCardEntry(e, &ce);
        ce.type = ct;

        CardTypeEntry *tEntry = NULL;
        int typeKey = (int)ct;
        HASH_FIND_INT(reg->byTypeValue, &typeKey, tEntry);
        if (tEntry == NULL) {
          tEntry = (CardTypeEntry *)malloc(sizeof(CardTypeEntry));
          memset(tEntry, 0, sizeof(CardTypeEntry));
          tEntry->type = typeKey;
          tEntry->values = NULL;
          HASH_ADD_INT(reg->byTypeValue, type, tEntry);
        }
        CardValueEntry *vEntry = (CardValueEntry *)malloc(sizeof(CardValueEntry));
        vEntry->value = ce.value;
        vEntry->entry = ce;
        HASH_ADD_INT(tEntry->values, value, vEntry);
      }
    }
  }

  cJSON_Delete(j);
}

GameCard cardRegistryGetCard(const CardRegistry *reg, CardType type, int value) {
  GameCard card;
  memset(&card, 0, sizeof(card));
  card.cardType = type;
  card.value = value;
  CardTypeEntry *typeEntry = NULL;
  int typeKey = (int)type;
  HASH_FIND_INT(reg->byTypeValue, &typeKey, typeEntry);
  if (typeEntry == NULL) {
    return card;
  }
  CardValueEntry *valueEntry = NULL;
  HASH_FIND_INT(typeEntry->values, &value, valueEntry);
  if (valueEntry == NULL) {
    return card;
  }
  const CardEntry *e = &valueEntry->entry;
  snprintf(card.slug, sizeof(card.slug), "%s", e->slug);
  card.cardType = e->type;
  card.value = e->value;
  snprintf(card.name, sizeof(card.name), "%s", e->name);
  snprintf(card.description, sizeof(card.description), "%s", e->description);
  card.spriteX = e->spriteX;
  card.spriteY = e->spriteY;
  card.spriteW = e->spriteW;
  card.spriteH = e->spriteH;
  return card;
}

GameCard cardRegistryGetMonster(const CardRegistry *reg, const char *biome, int value) {
  GameCard card;
  memset(&card, 0, sizeof(card));
  card.cardType = CARD_TYPE_MONSTER;
  card.value = value;
  MonsterBiomeEntry *biomeEntry = NULL;
  HASH_FIND_STR(reg->monsters, biome, biomeEntry);
  if (biomeEntry == NULL) {
    return card;
  }
  MonsterValueEntry *valueEntry = NULL;
  HASH_FIND_INT(biomeEntry->values, &value, valueEntry);
  if (valueEntry == NULL) {
    return card;
  }
  const MonsterEntry *e = &valueEntry->entry;
  card.value = e->value;
  snprintf(card.name, sizeof(card.name), "%s", e->name);
  snprintf(card.description, sizeof(card.description), "%s", e->description);
  card.spriteX = e->spriteX;
  card.spriteY = e->spriteY;
  card.spriteW = e->spriteW;
  card.spriteH = e->spriteH;
  return card;
}

bool cardRegistryHasCard(const CardRegistry *reg, CardType type, int value) {
  CardTypeEntry *typeEntry = NULL;
  int typeKey = (int)type;
  HASH_FIND_INT(reg->byTypeValue, &typeKey, typeEntry);
  if (typeEntry == NULL) {
    return false;
  }
  CardValueEntry *valueEntry = NULL;
  HASH_FIND_INT(typeEntry->values, &value, valueEntry);
  return valueEntry != NULL;
}

bool cardRegistryHasMonster(const CardRegistry *reg, const char *biome, int value) {
  MonsterBiomeEntry *biomeEntry = NULL;
  HASH_FIND_STR(reg->monsters, biome, biomeEntry);
  if (biomeEntry == NULL) {
    return false;
  }
  MonsterValueEntry *valueEntry = NULL;
  HASH_FIND_INT(biomeEntry->values, &value, valueEntry);
  return valueEntry != NULL;
}

void itemRegistryLoadFromJson(ItemRegistry *reg, const char *jsonStr) {
  memset(reg, 0, sizeof(ItemRegistry));
  if (jsonStr == NULL) {
    return;
  }
  cJSON *j = cJSON_Parse(jsonStr);
  if (j == NULL || !cJSON_IsArray(j)) {
    if (j != NULL) {
      cJSON_Delete(j);
    }
    return;
  }
  for (const cJSON *e = j->child; e != NULL; e = e->next) {
    ItemRegistryEntry *entry = (ItemRegistryEntry *)malloc(sizeof(ItemRegistryEntry));
    memset(entry, 0, sizeof(ItemRegistryEntry));

    const cJSON *item = cJSON_GetObjectItemCaseSensitive(e, "slug");
    if (cJSON_IsString(item)) {
      snprintf(entry->slug, sizeof(entry->slug), "%s", item->valuestring);
      snprintf(entry->entry.slug, sizeof(entry->entry.slug), "%s", item->valuestring);
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "name");
    if (cJSON_IsString(item)) {
      snprintf(entry->entry.name, sizeof(entry->entry.name), "%s", item->valuestring);
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "description");
    if (cJSON_IsString(item)) {
      snprintf(entry->entry.description, sizeof(entry->entry.description), "%s", item->valuestring);
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "allow_multiple");
    entry->entry.allowMultiple = cJSON_IsBool(item) ? cJSON_IsTrue(item) : true;
    const cJSON *sp = cJSON_GetObjectItemCaseSensitive(e, "sprite");
    if (cJSON_IsObject(sp)) {
      const cJSON *v = cJSON_GetObjectItemCaseSensitive(sp, "x");
      entry->entry.spriteX = cJSON_IsNumber(v) ? v->valueint : 0;
      v = cJSON_GetObjectItemCaseSensitive(sp, "y");
      entry->entry.spriteY = cJSON_IsNumber(v) ? v->valueint : 0;
      v = cJSON_GetObjectItemCaseSensitive(sp, "w");
      entry->entry.spriteW = cJSON_IsNumber(v) ? v->valueint : 0;
      v = cJSON_GetObjectItemCaseSensitive(sp, "h");
      entry->entry.spriteH = cJSON_IsNumber(v) ? v->valueint : 0;
    }
    if (entry->slug[0] != '\0') {
      HASH_ADD_STR(reg->bySlug, slug, entry);
    } else {
      free(entry);
    }
  }
  cJSON_Delete(j);
}

GameCard itemRegistryGetItem(const ItemRegistry *reg, const char *slug) {
  GameCard card;
  memset(&card, 0, sizeof(card));
  snprintf(card.slug, sizeof(card.slug), "%s", slug);
  card.cardType = CARD_TYPE_ITEM;
  snprintf(card.name, sizeof(card.name), "%s", slug);
  ItemRegistryEntry *entry = NULL;
  HASH_FIND_STR(reg->bySlug, slug, entry);
  if (entry == NULL) {
    return card;
  }
  const ItemEntry *e = &entry->entry;
  snprintf(card.name, sizeof(card.name), "%s", e->name);
  snprintf(card.description, sizeof(card.description), "%s", e->description);
  card.spriteX = e->spriteX;
  card.spriteY = e->spriteY;
  card.spriteW = e->spriteW;
  card.spriteH = e->spriteH;
  return card;
}

bool itemRegistryHasItem(const ItemRegistry *reg, const char *slug) {
  ItemRegistryEntry *entry = NULL;
  HASH_FIND_STR(reg->bySlug, slug, entry);
  return entry != NULL;
}

static void parseSpriteRect(const cJSON *obj, int *x, int *y, int *w, int *h) {
  const cJSON *sp = cJSON_GetObjectItemCaseSensitive(obj, "sprite");
  if (!cJSON_IsObject(sp)) {
    return;
  }
  const cJSON *v = cJSON_GetObjectItemCaseSensitive(sp, "x");
  if (cJSON_IsNumber(v) && x != NULL) {
    *x = v->valueint;
  }
  v = cJSON_GetObjectItemCaseSensitive(sp, "y");
  if (cJSON_IsNumber(v) && y != NULL) {
    *y = v->valueint;
  }
  v = cJSON_GetObjectItemCaseSensitive(sp, "w");
  if (cJSON_IsNumber(v) && w != NULL) {
    *w = v->valueint;
  }
  v = cJSON_GetObjectItemCaseSensitive(sp, "h");
  if (cJSON_IsNumber(v) && h != NULL) {
    *h = v->valueint;
  }
}

void heroRegistryFree(HeroRegistry *reg) {
  HeroRegistryEntry *entry = NULL;
  HeroRegistryEntry *tmp = NULL;
  HASH_ITER(hh, reg->bySlug, entry, tmp) {
    slugArrayFree(&entry->data.startingItems);
    HASH_DEL(reg->bySlug, entry);
    free(entry);
  }
  reg->bySlug = NULL;
}

void heroRegistryLoadFromJson(HeroRegistry *reg, const char *jsonStr) {
  memset(reg, 0, sizeof(HeroRegistry));
  if (jsonStr == NULL) {
    return;
  }
  cJSON *j = cJSON_Parse(jsonStr);
  if (j == NULL || !cJSON_IsArray(j)) {
    if (j != NULL) {
      cJSON_Delete(j);
    }
    return;
  }
  for (const cJSON *e = j->child; e != NULL; e = e->next) {
    HeroRegistryEntry *entry = (HeroRegistryEntry *)malloc(sizeof(HeroRegistryEntry));
    memset(entry, 0, sizeof(*entry));
    slugArrayInit(&entry->data.startingItems);
    entry->data.lifeMax = 10;
    entry->data.locked = true;

    const cJSON *item = cJSON_GetObjectItemCaseSensitive(e, "slug");
    if (cJSON_IsString(item)) {
      snprintf(entry->slug, sizeof(entry->slug), "%s", item->valuestring);
      snprintf(entry->data.slug, sizeof(entry->data.slug), "%s", item->valuestring);
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "name");
    if (cJSON_IsString(item)) {
      snprintf(entry->data.name, sizeof(entry->data.name), "%s", item->valuestring);
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "description");
    if (cJSON_IsString(item)) {
      snprintf(entry->data.description, sizeof(entry->data.description), "%s", item->valuestring);
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "life_max");
    if (cJSON_IsNumber(item)) {
      entry->data.lifeMax = item->valueint;
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "shield");
    if (cJSON_IsNumber(item)) {
      entry->data.shield = item->valueint;
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "cost");
    if (cJSON_IsNumber(item)) {
      entry->data.cost = item->valueint;
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "locked");
    entry->data.locked = cJSON_IsBool(item) ? cJSON_IsTrue(item) : true;
    item = cJSON_GetObjectItemCaseSensitive(e, "starting_items");
    if (cJSON_IsArray(item)) {
      for (const cJSON *b = item->child; b != NULL; b = b->next) {
        if (cJSON_IsString(b)) {
          slugArrayPush(&entry->data.startingItems, b->valuestring);
        }
      }
    }
    parseSpriteRect(e, &entry->data.spriteX, &entry->data.spriteY, NULL, NULL);
    if (entry->slug[0] != '\0') {
      HASH_ADD_STR(reg->bySlug, slug, entry);
    } else {
      slugArrayFree(&entry->data.startingItems);
      free(entry);
    }
  }
  cJSON_Delete(j);
}

HeroData heroRegistryGetHero(const HeroRegistry *reg, const char *slug) {
  HeroData data;
  memset(&data, 0, sizeof(data));
  snprintf(data.slug, sizeof(data.slug), "%s", slug);
  snprintf(data.name, sizeof(data.name), "%s", slug);
  data.lifeMax = 10;
  data.locked = true;
  HeroRegistryEntry *entry = NULL;
  HASH_FIND_STR(reg->bySlug, slug, entry);
  if (entry == NULL) {
    slugArrayInit(&data.startingItems);
    return data;
  }
  data = entry->data;
  slugArrayInit(&data.startingItems);
  for (int i = 0; i < entry->data.startingItems.count; ++i) {
    slugArrayPush(&data.startingItems, entry->data.startingItems.items[i].data);
  }
  return data;
}

void heroRegistryAllHeroes(const HeroRegistry *reg, HeroDataArray *out) {
  HeroRegistryEntry *entry = NULL;
  HeroRegistryEntry *tmp = NULL;
  HASH_ITER(hh, reg->bySlug, entry, tmp) {
    HeroData data = heroRegistryGetHero(reg, entry->slug);
    if (out->count == out->capacity) {
      int newCap = out->capacity == 0 ? 4 : out->capacity * 2;
      out->items = (HeroData *)realloc(out->items, (size_t)newCap * sizeof(HeroData));
      out->capacity = newCap;
    }
    out->items[out->count++] = data;
  }
}

void heroDataArrayFree(HeroDataArray *arr) {
  for (int i = 0; i < arr->count; ++i) {
    slugArrayFree(&arr->items[i].startingItems);
  }
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

bool heroRegistryHasHero(const HeroRegistry *reg, const char *slug) {
  HeroRegistryEntry *entry = NULL;
  HASH_FIND_STR(reg->bySlug, slug, entry);
  return entry != NULL;
}

static int jsonObjectIntKey(const cJSON *obj, const char *key) {
  const cJSON *v = cJSON_GetObjectItemCaseSensitive(obj, key);
  return cJSON_IsNumber(v) ? v->valueint : 0;
}

void levelRegistryLoadFromJson(LevelRegistry *reg, const char *jsonStr) {
  memset(reg, 0, sizeof(LevelRegistry));
  if (jsonStr == NULL) {
    return;
  }
  cJSON *j = cJSON_Parse(jsonStr);
  if (j == NULL || !cJSON_IsArray(j)) {
    if (j != NULL) {
      cJSON_Delete(j);
    }
    return;
  }
  for (const cJSON *e = j->child; e != NULL; e = e->next) {
    LevelData data;
    memset(&data, 0, sizeof(data));
    data.rows = jsonObjectIntKey(e, "rows") > 0 ? jsonObjectIntKey(e, "rows") : 15;
    data.monsterRate = jsonObjectIntKey(e, "monster_rate");
    data.shieldRate = jsonObjectIntKey(e, "shield_rate");
    data.healRate = jsonObjectIntKey(e, "heal_rate");
    data.goldRate = jsonObjectIntKey(e, "gold_rate");
    data.itemRate = jsonObjectIntKey(e, "item_rate");

    const cJSON *nb = cJSON_GetObjectItemCaseSensitive(e, "nb_cards_by_row");
    if (cJSON_IsObject(nb)) {
      for (const cJSON *k = nb->child; k != NULL; k = k->next) {
        if (!cJSON_IsNumber(k)) {
          continue;
        }
        int idx = atoi(k->string);
        if (idx >= 0 && idx < 16) {
          data.nbCardsByRow[idx] = k->valueint;
          data.nbCardsCount++;
        }
      }
    }

    const cJSON *mv = cJSON_GetObjectItemCaseSensitive(e, "monster_values");
    if (cJSON_IsObject(mv)) {
      for (const cJSON *k = mv->child; k != NULL; k = k->next) {
        if (!cJSON_IsNumber(k)) {
          continue;
        }
        int idx = atoi(k->string);
        if (idx >= 0 && idx < 32) {
          data.monsterValues[idx] = k->valueint;
          data.monsterValuesCount++;
        }
      }
    }

    if (reg->count == reg->capacity) {
      int newCap = reg->capacity == 0 ? 4 : reg->capacity * 2;
      reg->items = (LevelData *)realloc(reg->items, (size_t)newCap * sizeof(LevelData));
      reg->capacity = newCap;
    }
    reg->items[reg->count++] = data;
  }
  cJSON_Delete(j);
}

LevelData levelRegistryGetLevel(const LevelRegistry *reg, int level) {
  LevelData data;
  memset(&data, 0, sizeof(data));
  int idx = level - 1;
  if (idx >= 0 && idx < reg->count) {
    return reg->items[idx];
  }
  data.rows = 15;
  data.monsterRate = 100;
  data.shieldRate = 33;
  data.healRate = 33;
  data.goldRate = 33;
  data.itemRate = 1;
  for (int i = 1; i <= 9; ++i) {
    data.nbCardsByRow[i] = (i == 3) ? 75 : (i == 2) ? 15 : 10;
    data.monsterValues[i] = 10;
  }
  data.nbCardsCount = 10;
  data.monsterValuesCount = 10;
  return data;
}

void biomeRegistryLoadFromJson(BiomeRegistry *reg, const char *jsonStr) {
  memset(reg, 0, sizeof(BiomeRegistry));
  if (jsonStr == NULL) {
    return;
  }
  cJSON *j = cJSON_Parse(jsonStr);
  if (j == NULL || !cJSON_IsArray(j)) {
    if (j != NULL) {
      cJSON_Delete(j);
    }
    return;
  }
  for (const cJSON *e = j->child; e != NULL; e = e->next) {
    BiomeRegistryEntry *entry = (BiomeRegistryEntry *)malloc(sizeof(BiomeRegistryEntry));
    memset(entry, 0, sizeof(BiomeRegistryEntry));

    const cJSON *item = cJSON_GetObjectItemCaseSensitive(e, "slug");
    if (cJSON_IsString(item)) {
      snprintf(entry->slug, sizeof(entry->slug), "%s", item->valuestring);
      snprintf(entry->data.slug, sizeof(entry->data.slug), "%s", item->valuestring);
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "name");
    if (cJSON_IsString(item)) {
      snprintf(entry->data.name, sizeof(entry->data.name), "%s", item->valuestring);
    }
    item = cJSON_GetObjectItemCaseSensitive(e, "level");
    entry->data.level = cJSON_IsNumber(item) ? item->valueint : 1;
    if (entry->slug[0] != '\0') {
      HASH_ADD_STR(reg->bySlug, slug, entry);
    } else {
      free(entry);
    }
  }
  cJSON_Delete(j);
}

BiomeData biomeRegistryGetBiome(const BiomeRegistry *reg, const char *slug) {
  BiomeData data;
  memset(&data, 0, sizeof(data));
  snprintf(data.slug, sizeof(data.slug), "%s", slug);
  snprintf(data.name, sizeof(data.name), "%s", slug);
  data.level = 1;
  BiomeRegistryEntry *entry = NULL;
  HASH_FIND_STR(reg->bySlug, slug, entry);
  if (entry == NULL) {
    return data;
  }
  return entry->data;
}

void biomeRegistryGetBiomesForLevel(const BiomeRegistry *reg, int level, SlugArray *out) {
  slugArrayClear(out);
  BiomeRegistryEntry *entry = NULL;
  BiomeRegistryEntry *tmp = NULL;
  HASH_ITER(hh, reg->bySlug, entry, tmp) {
    if (entry->data.level == level) {
      slugArrayPush(out, entry->slug);
    }
  }
}

AllRegistries loadAllRegistries(void) {
  AllRegistries regs;
  memset(&regs, 0, sizeof(regs));

  char *cardsJson = readFile("assets/data/cards.json");
  cardRegistryLoadFromJson(&regs.cards, cardsJson);
  free(cardsJson);

  char *itemsJson = readFile("assets/data/items.json");
  itemRegistryLoadFromJson(&regs.items, itemsJson);
  free(itemsJson);

  char *heroesJson = readFile("assets/data/heroes.json");
  heroRegistryLoadFromJson(&regs.heroes, heroesJson);
  free(heroesJson);

  char *levelsJson = readFile("assets/data/levels.json");
  levelRegistryLoadFromJson(&regs.levels, levelsJson);
  free(levelsJson);

  char *biomesJson = readFile("assets/data/biomes.json");
  biomeRegistryLoadFromJson(&regs.biomes, biomesJson);
  free(biomesJson);

  return regs;
}

void enrichBoard(Board *board, const CardRegistry *cards, const ItemRegistry *items) {
  for (int row = 0; row < board->count; ++row) {
    for (int col = 0; col < board->rows[row].count; ++col) {
      GameCard *c = &board->rows[row].items[col].card;
      switch (c->cardType) {
      case CARD_TYPE_MONSTER: {
        GameCard enriched = cardRegistryGetMonster(cards, c->slug, c->value);
        if (enriched.name[0] != '\0') {
          snprintf(c->name, sizeof(c->name), "%s", enriched.name);
          snprintf(c->description, sizeof(c->description), "%s", enriched.description);
          c->spriteX = enriched.spriteX;
          c->spriteY = enriched.spriteY;
          c->spriteW = enriched.spriteW;
          c->spriteH = enriched.spriteH;
        }
        break;
      }
      case CARD_TYPE_SHIELD:
      case CARD_TYPE_HEAL:
      case CARD_TYPE_GOLD: {
        GameCard enriched = cardRegistryGetCard(cards, c->cardType, c->value);
        if (enriched.name[0] != '\0') {
          snprintf(c->slug, sizeof(c->slug), "%s", enriched.slug);
          snprintf(c->name, sizeof(c->name), "%s", enriched.name);
          snprintf(c->description, sizeof(c->description), "%s", enriched.description);
          c->spriteX = enriched.spriteX;
          c->spriteY = enriched.spriteY;
          c->spriteW = enriched.spriteW;
          c->spriteH = enriched.spriteH;
        }
        break;
      }
      case CARD_TYPE_ITEM:
      case CARD_TYPE_DROP: {
        if (c->slug[0] != '\0' && strcmp(c->slug, SLUG_ITEM) != 0) {
          GameCard enriched = itemRegistryGetItem(items, c->slug);
          if (enriched.name[0] != '\0') {
            snprintf(c->name, sizeof(c->name), "%s", enriched.name);
            snprintf(c->description, sizeof(c->description), "%s", enriched.description);
            c->spriteX = enriched.spriteX;
            c->spriteY = enriched.spriteY;
            c->spriteW = enriched.spriteW;
            c->spriteH = enriched.spriteH;
          }
        }
        break;
      }
      default:
        break;
      }
    }
  }
}

void freeAllRegistries(AllRegistries *regs) {
  // Cards
  {
    CardTypeEntry *typeEntry = NULL;
    CardTypeEntry *typeTmp = NULL;
    HASH_ITER(hh, regs->cards.byTypeValue, typeEntry, typeTmp) {
      CardValueEntry *valueEntry = NULL;
      CardValueEntry *valueTmp = NULL;
      HASH_ITER(hh, typeEntry->values, valueEntry, valueTmp) {
        HASH_DEL(typeEntry->values, valueEntry);
        free(valueEntry);
      }
      HASH_DEL(regs->cards.byTypeValue, typeEntry);
      free(typeEntry);
    }
  }
  {
    MonsterBiomeEntry *biomeEntry = NULL;
    MonsterBiomeEntry *biomeTmp = NULL;
    HASH_ITER(hh, regs->cards.monsters, biomeEntry, biomeTmp) {
      MonsterValueEntry *valueEntry = NULL;
      MonsterValueEntry *valueTmp = NULL;
      HASH_ITER(hh, biomeEntry->values, valueEntry, valueTmp) {
        HASH_DEL(biomeEntry->values, valueEntry);
        free(valueEntry);
      }
      HASH_DEL(regs->cards.monsters, biomeEntry);
      free(biomeEntry);
    }
  }

  // Items
  {
    ItemRegistryEntry *entry = NULL;
    ItemRegistryEntry *tmp = NULL;
    HASH_ITER(hh, regs->items.bySlug, entry, tmp) {
      HASH_DEL(regs->items.bySlug, entry);
      free(entry);
    }
  }

  // Heroes
  heroRegistryFree(&regs->heroes);

  // Levels
  free(regs->levels.items);
  regs->levels.items = NULL;
  regs->levels.count = 0;
  regs->levels.capacity = 0;

  // Biomes
  {
    BiomeRegistryEntry *entry = NULL;
    BiomeRegistryEntry *tmp = NULL;
    HASH_ITER(hh, regs->biomes.bySlug, entry, tmp) {
      HASH_DEL(regs->biomes.bySlug, entry);
      free(entry);
    }
  }
}