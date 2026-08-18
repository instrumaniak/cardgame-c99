// src/input/input.c — Global input handling implementation
#include "input/input.h"

#include <string.h>

static DragState s_dragState;

Vector2 virtualMousePosition(const Layout *layout) {
  return layoutScreenToVirtual(layout, GetMousePosition());
}

DragState *getDragState(void) {
  return &s_dragState;
}

void handleGlobalInput(void) {
  bool isAltDown = IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT);

  if (IsKeyPressed(KEY_F11) || (isAltDown && IsKeyPressed(KEY_ENTER))) {
    ToggleFullscreen();
  }
}