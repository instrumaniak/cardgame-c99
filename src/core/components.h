// src/core/components.h — Reusable data types and dynamic array helpers
#ifndef CARDGAME_CORE_COMPONENTS_H
#define CARDGAME_CORE_COMPONENTS_H

#include "core/types.h"

#include <stdbool.h>

// AnimState
void animStateStart(AnimState *anim, float duration, bool loop);
void animStateUpdate(AnimState *anim, float dt);
float animStateValue(const AnimState *anim);
bool animStateIsActive(const AnimState *anim);
bool animStateIsDone(const AnimState *anim);

// RNG
void rngSeed(Rng *rng, uint32_t seed);
int rngRange(Rng *rng, int min, int max); // [min, max] inclusive

// CardArray
void cardArrayInit(CardArray *arr);
void cardArrayFree(CardArray *arr);
void cardArrayClear(CardArray *arr);
void cardArrayPush(CardArray *arr, GameCard item);
void cardArrayRemove(CardArray *arr, int index);
GameCard *cardArrayGet(const CardArray *arr, int index);

// SlugArray
void slugArrayInit(SlugArray *arr);
void slugArrayFree(SlugArray *arr);
void slugArrayClear(SlugArray *arr);
void slugArrayPush(SlugArray *arr, const char *slug);
bool slugArrayContains(const SlugArray *arr, const char *slug);

// IntArray
void intArrayInit(IntArray *arr);
void intArrayFree(IntArray *arr);
void intArrayClear(IntArray *arr);
void intArrayPush(IntArray *arr, int value);

// HeroSaveArray
void heroSaveArrayInit(HeroSaveArray *arr);
void heroSaveArrayFree(HeroSaveArray *arr);
void heroSaveArrayClear(HeroSaveArray *arr);
void heroSaveArrayPush(HeroSaveArray *arr, HeroSave item);

// HeroArray
void heroArrayInit(HeroArray *arr);
void heroArrayFree(HeroArray *arr);
void heroArrayClear(HeroArray *arr);
void heroArrayPush(HeroArray *arr, GameHero item);

// SlotArray
void slotArrayInit(SlotArray *arr);
void slotArrayFree(SlotArray *arr);
void slotArrayClear(SlotArray *arr);

// VisualEffectArray
void visualEffectArrayInit(VisualEffectArray *arr);
void visualEffectArrayFree(VisualEffectArray *arr);
void visualEffectArrayClear(VisualEffectArray *arr);
void visualEffectArrayPush(VisualEffectArray *arr, VisualEffect item);
void visualEffectArrayRemoveDone(VisualEffectArray *arr);

// Board (2D array of CardSlot)
void boardInit(Board *board);
void boardFree(Board *board);
void boardResize(Board *board, int rows, int cols);
CardSlot *boardGet(Board *board, int row, int col);
int boardRows(const Board *board);
int boardCols(const Board *board, int row);

// Account
void accountInit(Account *account);
void accountCopy(Account *dst, const Account *src);
void accountFree(Account *account);

// GameState
void gameStateInit(GameState *state);
void gameStateFree(GameState *state);

#endif // CARDGAME_CORE_COMPONENTS_H