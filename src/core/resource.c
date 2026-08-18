// src/core/resource.c — ResourceManager implementation
// Precondition: InitAudioDevice() must be called before resourceManagerLoadAll()
#include "core/resource.h"

#include "raylib.h"

#include <stdio.h>
#include <string.h>

// "assets/img/cards.png" → "cards"
static const char *keyFromPath(const char *path) {
  return GetFileNameWithoutExt(path);
}

static bool hasExtension(const char *path, const char *ext) {
  const char *fileExt = GetFileExtension(path);
  if (fileExt == NULL) {
    return false;
  }
  // GetFileExtension returns ".png"; skip the dot
  return strcmp(fileExt + 1, ext) == 0;
}

void resourceManagerLoadAll(ResourceManager *res) {
  memset(res, 0, sizeof(ResourceManager));

  // Load textures (.png only)
  FilePathList imgFiles = LoadDirectoryFiles("assets/img");
  for (unsigned int i = 0; i < imgFiles.count; i++) {
    if (!hasExtension(imgFiles.paths[i], "png")) {
      continue;
    }
    if (res->textureCount >= RESOURCE_MAX_TEXTURES) {
      break;
    }
    const char *key = keyFromPath(imgFiles.paths[i]);
    TextureEntry *entry = &res->textures[res->textureCount++];
    snprintf(entry->key, sizeof(entry->key), "%s", key);
    entry->tex = LoadTexture(imgFiles.paths[i]);
  }
  UnloadDirectoryFiles(imgFiles);

  // Load sounds (.mp3 only)
  FilePathList sndFiles = LoadDirectoryFiles("assets/audio");
  for (unsigned int i = 0; i < sndFiles.count; i++) {
    if (!hasExtension(sndFiles.paths[i], "mp3")) {
      continue;
    }
    if (res->soundCount >= RESOURCE_MAX_SOUNDS) {
      break;
    }
    const char *key = keyFromPath(sndFiles.paths[i]);
    SoundEntry *entry = &res->sounds[res->soundCount++];
    snprintf(entry->key, sizeof(entry->key), "%s", key);
    entry->snd = LoadSound(sndFiles.paths[i]);
  }
  UnloadDirectoryFiles(sndFiles);

  // Load fonts (.ttf only)
  FilePathList fntFiles = LoadDirectoryFiles("assets/fonts");
  for (unsigned int i = 0; i < fntFiles.count; i++) {
    if (!hasExtension(fntFiles.paths[i], "ttf")) {
      continue;
    }
    if (res->fontCount >= RESOURCE_MAX_FONTS) {
      break;
    }
    const char *key = keyFromPath(fntFiles.paths[i]);
    FontEntry *entry = &res->fonts[res->fontCount++];
    snprintf(entry->key, sizeof(entry->key), "%s", key);
    entry->font = LoadFont(fntFiles.paths[i]);
  }
  UnloadDirectoryFiles(fntFiles);
}

void resourceManagerUnloadAll(ResourceManager *res) {
  for (int i = 0; i < res->textureCount; ++i) {
    UnloadTexture(res->textures[i].tex);
  }
  res->textureCount = 0;

  for (int i = 0; i < res->soundCount; ++i) {
    UnloadSound(res->sounds[i].snd);
  }
  res->soundCount = 0;

  for (int i = 0; i < res->fontCount; ++i) {
    UnloadFont(res->fonts[i].font);
  }
  res->fontCount = 0;
}

Texture2D resourceManagerTex(const ResourceManager *res, const char *key) {
  for (int i = 0; i < res->textureCount; ++i) {
    if (strcmp(res->textures[i].key, key) == 0) {
      return res->textures[i].tex;
    }
  }
  Texture2D zero;
  memset(&zero, 0, sizeof(zero));
  return zero;
}

Sound resourceManagerSnd(const ResourceManager *res, const char *key) {
  for (int i = 0; i < res->soundCount; ++i) {
    if (strcmp(res->sounds[i].key, key) == 0) {
      return res->sounds[i].snd;
    }
  }
  Sound zero;
  memset(&zero, 0, sizeof(zero));
  return zero;
}

Font resourceManagerFnt(const ResourceManager *res, const char *key) {
  for (int i = 0; i < res->fontCount; ++i) {
    if (strcmp(res->fonts[i].key, key) == 0) {
      return res->fonts[i].font;
    }
  }
  Font zero;
  memset(&zero, 0, sizeof(zero));
  return zero;
}

bool resourceManagerHasTex(const ResourceManager *res, const char *key) {
  for (int i = 0; i < res->textureCount; ++i) {
    if (strcmp(res->textures[i].key, key) == 0) {
      return true;
    }
  }
  return false;
}

bool resourceManagerHasSnd(const ResourceManager *res, const char *key) {
  for (int i = 0; i < res->soundCount; ++i) {
    if (strcmp(res->sounds[i].key, key) == 0) {
      return true;
    }
  }
  return false;
}

bool resourceManagerHasFnt(const ResourceManager *res, const char *key) {
  for (int i = 0; i < res->fontCount; ++i) {
    if (strcmp(res->fonts[i].key, key) == 0) {
      return true;
    }
  }
  return false;
}