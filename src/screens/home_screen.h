// src/screens/home_screen.h — Home screen: hero selection, account, game start
#ifndef CARDGAME_SCREENS_HOME_SCREEN_H
#define CARDGAME_SCREENS_HOME_SCREEN_H

#include "core/screen.h"
#include "core/types.h"

Screen *homeScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm);

#endif // CARDGAME_SCREENS_HOME_SCREEN_H