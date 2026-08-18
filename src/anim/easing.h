// src/anim/easing.h — Easing functions and visual effect factories
#ifndef CARDGAME_ANIM_EASING_H
#define CARDGAME_ANIM_EASING_H

#include "core/entities.h"
#include "core/components.h"

#include <string.h>

// Linear interpolation between a and b by factor t (0..1)
static inline float lerp(float a, float b, float t) {
  return a + (b - a) * t;
}

// Ease-in-out (quadratic): slow start and end, fast middle
static inline float easeInOut(float t) {
  return t < 0.5f ? 2 * t * t : 1 - (-2 * t + 2) * (-2 * t + 2) / 2;
}

// Ease-out (quadratic): fast start, slow end
static inline float easeOut(float t) {
  return 1 - (1 - t) * (1 - t);
}

// Bounce effect: defined in anim.c (non-trivial, requires branching)
float bounce(float t);

// Create a card flip effect (0.3s, scale Y 0→1)
static inline VisualEffect createCardFlip(float x, float y) {
  VisualEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.type = EFFECT_TYPE_CARD_FLIP;
  effect.x = x;
  effect.y = y;
  effect.value = 0.0f;
  animStateStart(&effect.anim, 0.3f, false);
  return effect;
}

// Create a damage flash effect (0.2s, red tint)
static inline VisualEffect createDamageFlash(float x, float y) {
  VisualEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.type = EFFECT_TYPE_DAMAGE_FLASH;
  effect.x = x;
  effect.y = y;
  effect.value = 0.0f;
  animStateStart(&effect.anim, 0.2f, false);
  return effect;
}

// Create a heal sparkle effect (0.5s, particles)
static inline VisualEffect createHealSparkle(float x, float y) {
  VisualEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.type = EFFECT_TYPE_HEAL_SPARKLE;
  effect.x = x;
  effect.y = y;
  effect.value = 0.0f;
  animStateStart(&effect.anim, 0.5f, false);
  return effect;
}

// Create a gold coin effect (0.4s, bounce scale)
static inline VisualEffect createGoldCoin(float x, float y) {
  VisualEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.type = EFFECT_TYPE_GOLD_COIN;
  effect.x = x;
  effect.y = y;
  effect.value = 0.0f;
  animStateStart(&effect.anim, 0.4f, false);
  return effect;
}

// Create a fog fade effect (0.5s, alpha 0→255)
static inline VisualEffect createFogFade(float x, float y) {
  VisualEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.type = EFFECT_TYPE_FOG_FADE;
  effect.x = x;
  effect.y = y;
  effect.value = 0.0f;
  animStateStart(&effect.anim, 0.5f, false);
  return effect;
}

// Create a screen shake effect (0.3s, random offset)
static inline VisualEffect createScreenShake(void) {
  VisualEffect effect;
  memset(&effect, 0, sizeof(effect));
  effect.type = EFFECT_TYPE_SCREEN_SHAKE;
  effect.x = 0.0f;
  effect.y = 0.0f;
  effect.value = 0.0f;
  animStateStart(&effect.anim, 0.3f, false);
  return effect;
}

#endif // CARDGAME_ANIM_EASING_H