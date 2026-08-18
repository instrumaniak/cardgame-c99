// src/core/sfx.c — Sound effect playback implementation
#include "core/sfx.h"

#include <string.h>

static const char *sfxSoundKey(Sfx sfx) {
  switch (sfx) {
  case SFX_HIT:
    return "hit";
  case SFX_SHIELD:
    return "shield";
  case SFX_EQUIP:
    return "equip";
  case SFX_DEAL_CARD:
    return "deal-card";
  case SFX_CHEST:
    return "chest";
  case SFX_COINS:
    return "coins";
  case SFX_LOSE:
    return "lose";
  case SFX_WIN:
    return "win";
  default:
    return NULL;
  }
}

void playSfx(const ResourceManager *res, Sfx sfx) {
  const char *key = sfxSoundKey(sfx);
  if (key == NULL) {
    return;
  }
  if (!resourceManagerHasSnd(res, key)) {
    return;
  }
  Sound snd = resourceManagerSnd(res, key);
  if (IsSoundPlaying(snd)) {
    StopSound(snd);
  }
  PlaySound(snd);
}