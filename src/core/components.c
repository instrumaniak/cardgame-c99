// src/core/components.c — AnimState, RNG, and dynamic array implementations
#include "core/components.h"
#include "core/slugs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void animStateStart(AnimState *anim, float duration, bool loop) {
  anim->t = 0.0f;
  anim->duration = duration;
  anim->loop = loop;
}

void animStateUpdate(AnimState *anim, float dt) {
  if (!animStateIsActive(anim)) {
    return;
  }
  anim->t += dt;
  if (anim->loop && anim->t >= anim->duration) {
    anim->t = (float)((double)anim->t - (double)anim->duration * (int)(anim->t / anim->duration));
  }
}

float animStateValue(const AnimState *anim) {
  if (anim->duration <= 0.0f) {
    return 0.0f;
  }
  float v = anim->t / anim->duration;
  if (v < 0.0f) {
    return 0.0f;
  }
  if (v > 1.0f) {
    return 1.0f;
  }
  return v;
}

bool animStateIsActive(const AnimState *anim) {
  return anim->t < anim->duration;
}

bool animStateIsDone(const AnimState *anim) {
  return anim->t >= anim->duration;
}

void rngSeed(Rng *rng, uint32_t seed) {
  rng->state = seed;
}

int rngRange(Rng *rng, int min, int max) {
  if (max <= min) {
    return min;
  }
  // xorshift32
  uint32_t x = rng->state;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  rng->state = x;
  uint32_t span = (uint32_t)(max - min + 1);
  return min + (int)(x % span);
}

static void *arrayGrow(void *items, int *capacity, int count, size_t elemSize) {
  if (count < *capacity) {
    return items;
  }
  int newCap = (*capacity == 0) ? 8 : (*capacity * 2);
  void *next = realloc(items, (size_t)newCap * elemSize);
  if (next == NULL) {
    return NULL;
  }
  *capacity = newCap;
  return next;
}

// CardArray
void cardArrayInit(CardArray *arr) {
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void cardArrayFree(CardArray *arr) {
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void cardArrayClear(CardArray *arr) {
  arr->count = 0;
}

void cardArrayPush(CardArray *arr, GameCard item) {
  arr->items = arrayGrow(arr->items, &arr->capacity, arr->count, sizeof(GameCard));
  if (arr->items == NULL) {
    return;
  }
  arr->items[arr->count++] = item;
}

void cardArrayRemove(CardArray *arr, int index) {
  if (index < 0 || index >= arr->count) {
    return;
  }
  for (int i = index; i < arr->count - 1; ++i) {
    arr->items[i] = arr->items[i + 1];
  }
  arr->count--;
}

GameCard *cardArrayGet(const CardArray *arr, int index) {
  if (index < 0 || index >= arr->count) {
    return NULL;
  }
  return &arr->items[index];
}

// SlugArray
void slugArrayInit(SlugArray *arr) {
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void slugArrayFree(SlugArray *arr) {
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void slugArrayClear(SlugArray *arr) {
  arr->count = 0;
}

void slugArrayPush(SlugArray *arr, const char *slug) {
  arr->items = arrayGrow(arr->items, &arr->capacity, arr->count, sizeof(Slug));
  if (arr->items == NULL) {
    return;
  }
  Slug *s = &arr->items[arr->count++];
  snprintf(s->data, sizeof(s->data), "%s", slug);
}

bool slugArrayContains(const SlugArray *arr, const char *slug) {
  for (int i = 0; i < arr->count; ++i) {
    if (strcmp(arr->items[i].data, slug) == 0) {
      return true;
    }
  }
  return false;
}

// IntArray
void intArrayInit(IntArray *arr) {
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void intArrayFree(IntArray *arr) {
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void intArrayClear(IntArray *arr) {
  arr->count = 0;
}

void intArrayPush(IntArray *arr, int value) {
  arr->items = arrayGrow(arr->items, &arr->capacity, arr->count, sizeof(int));
  if (arr->items == NULL) {
    return;
  }
  arr->items[arr->count++] = value;
}

// HeroSaveArray
void heroSaveArrayInit(HeroSaveArray *arr) {
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void heroSaveArrayFree(HeroSaveArray *arr) {
  for (int i = 0; i < arr->count; ++i) {
    slugArrayFree(&arr->items[i].bag);
  }
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void heroSaveArrayClear(HeroSaveArray *arr) {
  arr->count = 0;
}

void heroSaveArrayPush(HeroSaveArray *arr, HeroSave item) {
  arr->items = arrayGrow(arr->items, &arr->capacity, arr->count, sizeof(HeroSave));
  if (arr->items == NULL) {
    return;
  }
  arr->items[arr->count++] = item;
}

// HeroArray
void heroArrayInit(HeroArray *arr) {
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void heroArrayFree(HeroArray *arr) {
  for (int i = 0; i < arr->count; ++i) {
    slugArrayFree(&arr->items[i].startingItems);
  }
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void heroArrayClear(HeroArray *arr) {
  arr->count = 0;
}

void heroArrayPush(HeroArray *arr, GameHero item) {
  arr->items = arrayGrow(arr->items, &arr->capacity, arr->count, sizeof(GameHero));
  if (arr->items == NULL) {
    return;
  }
  arr->items[arr->count++] = item;
}

// SlotArray
void slotArrayInit(SlotArray *arr) {
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void slotArrayFree(SlotArray *arr) {
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void slotArrayClear(SlotArray *arr) {
  arr->count = 0;
}

// VisualEffectArray
void visualEffectArrayInit(VisualEffectArray *arr) {
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void visualEffectArrayFree(VisualEffectArray *arr) {
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

void visualEffectArrayClear(VisualEffectArray *arr) {
  arr->count = 0;
}

void visualEffectArrayPush(VisualEffectArray *arr, VisualEffect item) {
  arr->items = arrayGrow(arr->items, &arr->capacity, arr->count, sizeof(VisualEffect));
  if (arr->items == NULL) {
    return;
  }
  arr->items[arr->count++] = item;
}

void visualEffectArrayRemoveDone(VisualEffectArray *arr) {
  int write = 0;
  for (int i = 0; i < arr->count; ++i) {
    if (!animStateIsDone(&arr->items[i].anim)) {
      arr->items[write++] = arr->items[i];
    }
  }
  arr->count = write;
}

// Board
void boardInit(Board *board) {
  board->rows = NULL;
  board->count = 0;
  board->capacity = 0;
}

void boardFree(Board *board) {
  for (int i = 0; i < board->count; ++i) {
    slotArrayFree(&board->rows[i]);
  }
  free(board->rows);
  board->rows = NULL;
  board->count = 0;
  board->capacity = 0;
}

void boardResize(Board *board, int rows, int cols) {
  if (rows > board->capacity) {
    int newCap = (board->capacity == 0) ? 8 : board->capacity;
    while (newCap < rows) {
      newCap *= 2;
    }
    board->rows = realloc(board->rows, (size_t)newCap * sizeof(SlotArray));
    board->capacity = newCap;
  }
  for (int i = 0; i < rows; ++i) {
    if (i < board->count) {
      slotArrayFree(&board->rows[i]);
    }
    slotArrayInit(&board->rows[i]);
    board->rows[i].count = cols;
    board->rows[i].capacity = cols;
    board->rows[i].items = calloc((size_t)cols, sizeof(CardSlot));
  }
  board->count = rows;
}

CardSlot *boardGet(Board *board, int row, int col) {
  if (row < 0 || row >= board->count) {
    return NULL;
  }
  SlotArray *rowArr = &board->rows[row];
  if (col < 0 || col >= rowArr->count) {
    return NULL;
  }
  return &rowArr->items[col];
}

int boardRows(const Board *board) {
  return board->count;
}

int boardCols(const Board *board, int row) {
  if (row < 0 || row >= board->count) {
    return 0;
  }
  return board->rows[row].count;
}

// Account
void accountInit(Account *account) {
  account->gold = 0;
  heroSaveArrayInit(&account->heroes);
  snprintf(account->language, sizeof(account->language), "%s", LANG_ENGLISH);
}

void accountCopy(Account *dst, const Account *src) {
  dst->gold = src->gold;
  snprintf(dst->language, sizeof(dst->language), "%s", src->language);
  heroSaveArrayInit(&dst->heroes);
  for (int i = 0; i < src->heroes.count; ++i) {
    HeroSave hero = src->heroes.items[i];
    slugArrayInit(&hero.bag);
    for (int b = 0; b < src->heroes.items[i].bag.count; ++b) {
      slugArrayPush(&hero.bag, src->heroes.items[i].bag.items[b].data);
    }
    heroSaveArrayPush(&dst->heroes, hero);
  }
}

void accountFree(Account *account) {
  heroSaveArrayFree(&account->heroes);
}

// GameState
void gameStateInit(GameState *state) {
  memset(state, 0, sizeof(GameState));
  cardArrayInit(&state->player.inventory.items);
  boardInit(&state->board);
  slugArrayInit(&state->visitedBiomes);
  visualEffectArrayInit(&state->effects);
  state->status = GAME_STATUS_NOT_STARTED;
}

void gameStateFree(GameState *state) {
  cardArrayFree(&state->player.inventory.items);
  boardFree(&state->board);
  slugArrayFree(&state->visitedBiomes);
  visualEffectArrayFree(&state->effects);
}