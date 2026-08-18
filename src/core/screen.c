// src/core/screen.c — ScreenManager state transitions
#include "core/screen.h"

#include "core/layout.h"
#include "core/resource.h"
#include "screens/game_screen.h"
#include "screens/home_screen.h"
#include "screens/lose_screen.h"
#include "screens/win_screen.h"

#include <string.h>

void screenManagerInit(ScreenManager *sm, ResourceManager *res, Layout *layout) {
  memset(sm, 0, sizeof(ScreenManager));
  sm->screens[SCREEN_ID_HOME] = homeScreenCreate(res, layout, sm);
  sm->screens[SCREEN_ID_GAME] = gameScreenCreate(res, layout, sm);
  sm->screens[SCREEN_ID_WIN] = winScreenCreate(res, layout, sm);
  sm->screens[SCREEN_ID_LOSE] = loseScreenCreate(res, layout, sm);
  sm->current = NULL;
  sm->next = NULL;
}

void screenManagerSwitchTo(ScreenManager *sm, ScreenID id) {
  sm->next = sm->screens[id];
}

void screenManagerUpdate(ScreenManager *sm, float dt) {
  if (sm->current != sm->next) {
    if (sm->current != NULL && sm->current->onExit != NULL) {
      sm->current->onExit(sm->current);
    }
    sm->current = sm->next;
    if (sm->current != NULL && sm->current->onEnter != NULL) {
      sm->current->onEnter(sm->current);
    }
  }
  if (sm->current != NULL && sm->current->update != NULL) {
    sm->current->update(sm->current, dt);
  }
}

void screenManagerDraw(ScreenManager *sm) {
  if (sm->current != NULL && sm->current->draw != NULL) {
    sm->current->draw(sm->current);
  }
}

ScreenID screenManagerCurrentId(const ScreenManager *sm) {
  if (sm->current != NULL) {
    return sm->current->id;
  }
  return SCREEN_ID_HOME;
}

Screen *screenManagerGetScreen(ScreenManager *sm, ScreenID id) {
  return sm->screens[id];
}

void screenManagerSetSelectedHero(ScreenManager *sm, ScreenID id, const GameHero *hero) {
  if (sm->screens[id] != NULL && sm->screens[id]->setSelectedHero != NULL) {
    sm->screens[id]->setSelectedHero(sm->screens[id], hero);
  }
}