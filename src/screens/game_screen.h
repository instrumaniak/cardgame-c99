// src/screens/game_screen.h — Game screen: full gameplay loop orchestrator
#ifndef CARDGAME_SCREENS_GAME_SCREEN_H
#define CARDGAME_SCREENS_GAME_SCREEN_H

#include "core/screen.h"
#include "core/types.h"

Screen *gameScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm);

#endif // CARDGAME_SCREENS_GAME_SCREEN_H