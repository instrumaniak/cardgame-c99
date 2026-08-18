// src/core/layout.c — Letterbox scaling implementation
#include "core/layout.h"

void layoutInit(Layout *layout) {
  layout->renderTexture = LoadRenderTexture(DESIGN_WIDTH, DESIGN_HEIGHT);
  layout->dstRect.x = 0;
  layout->dstRect.y = 0;
  layout->dstRect.width = 0;
  layout->dstRect.height = 0;
  layout->scaleX = 1.0f;
  layout->scaleY = 1.0f;
}

void layoutCompute(Layout *layout, int windowWidth, int windowHeight) {
  float designAspect = (float)DESIGN_WIDTH / DESIGN_HEIGHT;
  float windowAspect = (float)windowWidth / windowHeight;

  if (windowAspect > designAspect) {
    // Window is wider → letterbox horizontally
    float scaledHeight = (float)windowHeight;
    float scaledWidth = scaledHeight * designAspect;
    float offsetX = (windowWidth - scaledWidth) / 2.0f;
    layout->dstRect.x = offsetX;
    layout->dstRect.y = 0;
    layout->dstRect.width = scaledWidth;
    layout->dstRect.height = scaledHeight;
    layout->scaleX = scaledWidth / DESIGN_WIDTH;
    layout->scaleY = scaledHeight / DESIGN_HEIGHT;
  } else {
    // Window is taller → pillarbox vertically
    float scaledWidth = (float)windowWidth;
    float scaledHeight = scaledWidth / designAspect;
    float offsetY = (windowHeight - scaledHeight) / 2.0f;
    layout->dstRect.x = 0;
    layout->dstRect.y = offsetY;
    layout->dstRect.width = scaledWidth;
    layout->dstRect.height = scaledHeight;
    layout->scaleX = scaledWidth / DESIGN_WIDTH;
    layout->scaleY = scaledHeight / DESIGN_HEIGHT;
  }
}

Vector2 layoutVirtualToScreen(const Layout *layout, Vector2 virt) {
  Vector2 result;
  result.x = layout->dstRect.x + virt.x * layout->scaleX;
  result.y = layout->dstRect.y + virt.y * layout->scaleY;
  return result;
}

Vector2 layoutScreenToVirtual(const Layout *layout, Vector2 screen) {
  Vector2 result;
  result.x = (screen.x - layout->dstRect.x) / layout->scaleX;
  result.y = (screen.y - layout->dstRect.y) / layout->scaleY;
  return result;
}