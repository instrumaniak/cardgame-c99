// src/core/resource.h — Resource cache for textures, sounds, and fonts
#ifndef CARDGAME_CORE_RESOURCE_H
#define CARDGAME_CORE_RESOURCE_H

#include "raylib.h"

#include <stdbool.h>

#define RESOURCE_MAX_TEXTURES 64
#define RESOURCE_MAX_SOUNDS 16
#define RESOURCE_MAX_FONTS 8
#define RESOURCE_KEY_LEN 64

typedef struct {
  char key[RESOURCE_KEY_LEN];
  Texture2D tex;
} TextureEntry;

typedef struct {
  char key[RESOURCE_KEY_LEN];
  Sound snd;
} SoundEntry;

typedef struct {
  char key[RESOURCE_KEY_LEN];
  Font font;
} FontEntry;

typedef struct ResourceManager {
  TextureEntry textures[RESOURCE_MAX_TEXTURES];
  int textureCount;
  SoundEntry sounds[RESOURCE_MAX_SOUNDS];
  int soundCount;
  FontEntry fonts[RESOURCE_MAX_FONTS];
  int fontCount;
} ResourceManager;

// Precondition: InitAudioDevice() must be called before resourceManagerLoadAll()
void resourceManagerLoadAll(ResourceManager *res);
void resourceManagerUnloadAll(ResourceManager *res);

Texture2D resourceManagerTex(const ResourceManager *res, const char *key);
Sound resourceManagerSnd(const ResourceManager *res, const char *key);
Font resourceManagerFnt(const ResourceManager *res, const char *key);

bool resourceManagerHasTex(const ResourceManager *res, const char *key);
bool resourceManagerHasSnd(const ResourceManager *res, const char *key);
bool resourceManagerHasFnt(const ResourceManager *res, const char *key);

#endif // CARDGAME_CORE_RESOURCE_H