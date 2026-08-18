// src/logic/card_effects.h — Card effect resolution for all card types
// Pure game logic layer: no raylib includes, no I/O
#ifndef CARDGAME_LOGIC_CARD_EFFECTS_H
#define CARDGAME_LOGIC_CARD_EFFECTS_H

#include "core/types.h"

CardEffect resolveCard(const GameCard *card, PlayerState *player, CardArray *items, Rng *rng);

CardEffect resolveMonster(const GameCard *card, PlayerState *player, CardArray *items);
CardEffect resolveShield(const GameCard *card, PlayerState *player, const CardArray *items);
CardEffect resolveHeal(const GameCard *card, PlayerState *player, const CardArray *items);
CardEffect resolveGold(const GameCard *card, PlayerState *player, CardArray *items, Rng *rng);
CardEffect resolveItem(const GameCard *card);
CardEffect resolveDrop(const GameCard *card);
CardEffect resolvePlace(const GameCard *card);
CardEffect resolveBiome(const GameCard *card);
CardEffect resolveEnd(void);

#endif // CARDGAME_LOGIC_CARD_EFFECTS_H