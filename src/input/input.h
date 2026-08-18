// src/input/input.h — Global input handling and drag state
#ifndef CARDGAME_INPUT_INPUT_H
#define CARDGAME_INPUT_INPUT_H

#include "core/layout.h"
#include "raylib.h"

#include <stdbool.h>

typedef struct {
  bool active;
  Vector2 offset;
  Vector2 position;
  int hoveredCol;
  bool hoverValid;
  int sourceIndex;
} DragState;

Vector2 virtualMousePosition(const Layout *layout);
DragState *getDragState(void);
void handleGlobalInput(void);

#endif // CARDGAME_INPUT_INPUT_H