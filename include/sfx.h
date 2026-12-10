#ifndef SFX_H
#define SFX_H

#include <stdbool.h>
#include "raylib.h"

typedef enum SfxType {
    SFX_TYPE_BULLET = 0,
    SFX_TYPE_DESTROY
} SfxType_t;

typedef struct SfxSystem {
    Music music;
    bool musicLoaded;

    Sound bulletHit;
    bool bulletHitLoaded;

    Sound planeDestroy;
    bool planeDestroyLoaded;

    bool sfxInitialized;
} SfxSystem_t;

bool Sfx_Init(SfxSystem_t *sfx, const char *musicPath, const char *bulletPath, const char *destroyPath);
void Sfx_Unload(SfxSystem_t *sfx);

void Sfx_StartMusic(SfxSystem_t *sfx);
void Sfx_Update(SfxSystem_t *sfx);
void Sfx_Play(SfxSystem_t *sfx, SfxType_t type);

#endif // SFX_H