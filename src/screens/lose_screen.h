// src/screens/lose_screen.h — Defeat screen: shows results and handles play again / main menu
#ifndef CARDGAME_SCREENS_LOSE_SCREEN_H
#define CARDGAME_SCREENS_LOSE_SCREEN_H

#include "core/screen.h"
#include "core/types.h"

Screen *loseScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm);

void loseScreenSetResult(
  Screen *self, const GameHero *hero, const Account *account, int goldEarned, int score
);

#endif // CARDGAME_SCREENS_LOSE_SCREEN_H