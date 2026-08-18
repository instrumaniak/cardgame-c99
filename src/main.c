// src/main.c — application entry point
#include "core/constants.h"
#include "core/layout.h"
#include "core/resource.h"
#include "core/screen.h"
#include "input/input.h"
#include "raylib.h"

int main(void) {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(DESIGN_WIDTH, DESIGN_HEIGHT, "Drop the Volunteer");
  if (!IsWindowReady()) {
    return 1;
  }

  InitAudioDevice();
  SetTargetFPS(TARGET_FPS);

  ResourceManager res;
  resourceManagerLoadAll(&res);

  Layout layout;
  layoutInit(&layout);

  ScreenManager screens;
  screenManagerInit(&screens, &res, &layout);
  screenManagerSwitchTo(&screens, SCREEN_ID_HOME);

  while (!WindowShouldClose()) {
    float dt = GetFrameTime();
    int windowWidth = GetScreenWidth();
    int windowHeight = GetScreenHeight();

    handleGlobalInput();

    if (windowWidth <= 0 || windowHeight <= 0) {
      screenManagerUpdate(&screens, dt);
      continue;
    }

    layoutCompute(&layout, windowWidth, windowHeight);

    screenManagerUpdate(&screens, dt);

    BeginTextureMode(layout.renderTexture);
    ClearBackground(BLACK);
    screenManagerDraw(&screens);
    EndTextureMode();

    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexturePro(
      layout.renderTexture.texture,
      (Rectangle){
        0.0f,
        0.0f,
        (float)layout.renderTexture.texture.width,
        -(float)layout.renderTexture.texture.height,
      },
      layout.dstRect,
      (Vector2){0.0f, 0.0f},
      0.0f,
      WHITE
    );
    EndDrawing();
  }

  resourceManagerUnloadAll(&res);
  UnloadRenderTexture(layout.renderTexture);
  CloseAudioDevice();
  CloseWindow();
  return 0;
}