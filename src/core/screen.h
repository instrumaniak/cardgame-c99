// src/core/screen.h — Screen interface and ScreenManager state transitions
#ifndef CARDGAME_CORE_SCREEN_H
#define CARDGAME_CORE_SCREEN_H

#include "core/types.h"

typedef struct ResourceManager ResourceManager;
typedef struct Layout Layout;
typedef struct ScreenManager ScreenManager;

typedef struct Screen Screen;

typedef void (*ScreenOnEnter)(Screen *self);
typedef void (*ScreenOnExit)(Screen *self);
typedef void (*ScreenUpdate)(Screen *self, float dt);
typedef void (*ScreenDraw)(Screen *self);
typedef void (*ScreenSetSelectedHero)(Screen *self, const GameHero *hero);

struct Screen {
  ResourceManager *res;
  Layout *layout;
  ScreenManager *screenManager;
  ScreenID id;
  ScreenOnEnter onEnter;
  ScreenOnExit onExit;
  ScreenUpdate update;
  ScreenDraw draw;
  ScreenSetSelectedHero setSelectedHero;
};

typedef struct ScreenManager {
  Screen *screens[4];
  Screen *current;
  Screen *next;
} ScreenManager;

void screenManagerInit(ScreenManager *sm, ResourceManager *res, Layout *layout);
void screenManagerSwitchTo(ScreenManager *sm, ScreenID id);
void screenManagerUpdate(ScreenManager *sm, float dt);
void screenManagerDraw(ScreenManager *sm);
ScreenID screenManagerCurrentId(const ScreenManager *sm);
Screen *screenManagerGetScreen(ScreenManager *sm, ScreenID id);
void screenManagerSetSelectedHero(ScreenManager *sm, ScreenID id, const GameHero *hero);

// Screen factories (implemented in screens/*.c)
Screen *homeScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm);
Screen *gameScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm);
Screen *winScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm);
Screen *loseScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm);

#endif // CARDGAME_CORE_SCREEN_H