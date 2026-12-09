#include "vfx.h"

static bool Vfx_IsActive(const void *item) {
    const Vfx_t *vfx = (const Vfx_t*)item;
    return vfx && vfx->active;
}

static void Vfx_SetActive(void *item, bool active){
    Vfx_t *vfx = (Vfx_t*)item;
    if (!vfx) return;

    if (!active){
        *vfx = (Vfx_t){0};
    }
    else{
        vfx->active = true;
    }
}

bool VfxPool_Init(VfxPool_t *vp, size_t capacity){
    if (!vp || capacity == 0) return false;
    *vp = (VfxPool_t){0};
    return Pool_Init(&vp->pool, sizeof(Vfx_t), capacity, Vfx_IsActive, Vfx_SetActive);
}

void VfxPool_Destroy(VfxPool_t *vp){
    if (!vp) return;
    Pool_Destroy(&vp->pool);
}

bool VfxPool_Spawn(VfxPool_t *vp, VfxType_t type, Vector2 position){
    if (!vp) return false;

    Vfx_t *vfx = (Vfx_t*)Pool_Acquire(&vp->pool);
    if (!vfx) return false;

    vfx->active = true;
    vfx->type = type;
    vfx->position = position;
    vfx->frame = 0;
    vfx->timer = 0.0f;
    vfx->frameTimer = VFX_TIME_BETWEEN_FRAME;
    vfx->maxFrame = (type == VFX_TYPE_DESTROY) ? VFX_DESTROY_FRAMES : VFX_HIT_FRAMES;
    return type;
}

void VfxPool_Update(VfxPool_t *vp, float deltaTime){
    if (!vp || deltaTime <= 0.0f) return;

    size_t capacity = Pool_Capacity(&vp->pool);
    for (size_t i = 0; i < capacity; ++i){
        Vfx_t *vfx = (Vfx_t*)Pool_Get(&vp->pool, i);
        if (!vfx || !vfx->active) continue;
        
        vfx->timer += deltaTime;
        if (vfx->timer >= vfx->frameTimer) {
            vfx->timer -= vfx->frameTimer;
            vfx->frame++;
            if(vfx->frame >= vfx->maxFrame){
                Pool_Release(&vp->pool, vfx);
            }
        }
    }
}

void VfxPool_Draw(const VfxPool_t *vp, const RendererSystem_t *r){
    if (!vp || !r || !r->loaded) return;

    static const SpriteId_t hitSprites[VFX_HIT_FRAMES] = {
        SPR_VFX_HIT_0,
        SPR_VFX_HIT_1,
        SPR_VFX_HIT_2,
        SPR_VFX_HIT_3,
        SPR_VFX_HIT_4,
        SPR_VFX_HIT_5
    };

    static const SpriteId_t destroySprites[VFX_DESTROY_FRAMES] = {
        SPR_VFX_DESTROY_0,
        SPR_VFX_DESTROY_1,
        SPR_VFX_DESTROY_2,
        SPR_VFX_DESTROY_3,
        SPR_VFX_DESTROY_4,
        SPR_VFX_DESTROY_5,
        SPR_VFX_DESTROY_6
    };

    size_t capacity = Pool_Capacity(&vp->pool);
    for (size_t i = 0; i < capacity; ++i){
        const Vfx_t *vfx = (const Vfx_t*)Pool_Get(&vp->pool, i);
        if(!vfx || !vfx->active) continue;

        int frame = vfx->frame;
        if (frame < 0) frame = 0;
        
        SpriteId_t spriteId;
        if (vfx->type == VFX_TYPE_DESTROY){
            if (frame >= VFX_DESTROY_FRAMES) frame = VFX_DESTROY_FRAMES - 1;
            spriteId = destroySprites[frame];
        }
        else{
            if (frame >= VFX_HIT_FRAMES) frame = VFX_HIT_FRAMES - 1;
            spriteId = hitSprites[frame];
        }

        Renderer_DrawSprite(r, spriteId, vfx->position, 1.0f, 0.0f, WHITE);
    }
}

void Vfx_OnCollision(void *data, int vfxType, Vector2 position){
    VfxPool_t *vp = (VfxPool_t*)data;
    if (!vp) return;

    VfxType_t type = (vfxType == 1) ? VFX_TYPE_DESTROY : VFX_TYPE_HIT;
    VfxPool_Spawn(vp, type, position);
}