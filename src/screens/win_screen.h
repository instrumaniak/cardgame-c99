// src/screens/win_screen.h — Victory screen: shows results and handles play again / main menu
#ifndef CARDGAME_SCREENS_WIN_SCREEN_H
#define CARDGAME_SCREENS_WIN_SCREEN_H

#include "core/screen.h"
#include "core/types.h"

Screen *winScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm);

void winScreenSetResult(
  Screen *self, const GameHero *hero, const Account *account, int goldEarned, int score
);

#endif // CARDGAME_SCREENS_WIN_SCREEN_H