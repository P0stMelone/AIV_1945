#include "sfx.h"

bool Sfx_Init(SfxSystem_t *sfx, const char *musicPath, const char *bulletPath, const char *destroyPath){
    if (!sfx) return false;

    *sfx = (SfxSystem_t){0};

    InitAudioDevice();
    if(!IsAudioDeviceReady()) return false;
    sfx->sfxInitialized = true;

    if (musicPath) {
        sfx->music = LoadMusicStream(musicPath);
        sfx->music.looping = true;
        sfx->musicLoaded = true;
    }

    if (bulletPath){
        sfx->bulletHit = LoadSound(bulletPath);
        sfx->bulletHitLoaded = true;
    }

    if (destroyPath){
        sfx->planeDestroy = LoadSound(destroyPath);
        sfx->planeDestroyLoaded = true;
    }

    return true;
}

void Sfx_Unload(SfxSystem_t *sfx){
    if (!sfx) return;

    if (sfx->musicLoaded){
        StopMusicStream(sfx->music);
        UnloadMusicStream(sfx->music);
        sfx->music = (Music){0};
        sfx->musicLoaded = false;
    }

    if (sfx->bulletHitLoaded){
        UnloadSound(sfx->bulletHit);
        sfx->bulletHit = (Sound){0};
        sfx->bulletHitLoaded = false;
    }

    if (sfx->planeDestroyLoaded){
        UnloadSound(sfx->planeDestroy);
        sfx->planeDestroy = (Sound){0};
        sfx->planeDestroyLoaded = false;
    }

    if(sfx->sfxInitialized){
        CloseAudioDevice();
        sfx->sfxInitialized = false;
    }
}

void Sfx_StartMusic(SfxSystem_t *sfx){
    if (!sfx || !sfx->sfxInitialized || !sfx->musicLoaded) return;
    if(!IsMusicStreamPlaying(sfx->music)){
        PlayMusicStream(sfx->music);
    }
}

void Sfx_Update(SfxSystem_t *sfx){
    if (!sfx || !sfx->sfxInitialized || !sfx->musicLoaded) return;
    UpdateMusicStream(sfx->music);
}

void Sfx_Play(SfxSystem_t *sfx, SfxType_t type){
    if (!sfx || !sfx->sfxInitialized) return;

    if (type == SFX_TYPE_BULLET && sfx->bulletHitLoaded){
        PlaySound(sfx->bulletHit);
    }
    else if (type == SFX_TYPE_DESTROY && sfx->planeDestroyLoaded){
        PlaySound(sfx->planeDestroy);
    }
}