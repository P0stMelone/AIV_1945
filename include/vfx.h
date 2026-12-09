#ifndef VFX_H
#define VFX_H

#include <stdbool.h>
#include <stddef.h>
#include "raylib.h"
#include "pool.h"
#include "renderer.h"

#define VFX_POOL_CAPACITY 32
#define VFX_HIT_FRAMES 6
#define VFX_DESTROY_FRAMES 7
#define VFX_TIME_BETWEEN_FRAME 0.05f

typedef enum VfxType {
    VFX_TYPE_HIT = 0,
    VFX_TYPE_DESTROY
} VfxType_t;

typedef struct Vfx {
    bool active;
    VfxType_t type;
    Vector2 position;
    int frame;
    int maxFrame;
    float timer;
    float frameTimer;
} Vfx_t;

typedef struct VfxPool {
    GenericPool_t pool;
} VfxPool_t;

bool VfxPool_Init(VfxPool_t *vp, size_t capacity);
void VfxPool_Destroy(VfxPool_t *vp);
bool VfxPool_Spawn(VfxPool_t *vp, VfxType_t type, Vector2 position);
void VfxPool_Update(VfxPool_t *vp, float deltaTime);
void VfxPool_Draw(const VfxPool_t *vp, const RendererSystem_t *r);

void Vfx_OnCollision(void *data, int vfxType, Vector2 position);

#endif // VFX_H