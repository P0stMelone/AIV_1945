#include "bullet.h"

static bool Bullet_IsActive(const void *item){
    const Bullet_t *b = (const Bullet_t*)item;
    return b && b->active;
}

static void Bullet_SetActive(void *item, bool active){
    Bullet_t *b = (Bullet_t*)item;
    if(!b) return;

    if(!active){
        *b = (Bullet_t){0};
    } 
    else{
        b->active = true;
    }
}

bool BulletPool_Init(BulletPool_t *bp, size_t capacity){
    if(!bp || capacity == 0) return false;

    *bp = (BulletPool_t){0};
    return Pool_Init(&bp->pool, sizeof(Bullet_t), capacity, Bullet_IsActive, Bullet_SetActive);
}

void BulletPool_Destroy(BulletPool_t *bp){
    if (!bp) return;
    Pool_Destroy(&bp->pool);
}

bool BulletPool_Spawn(BulletPool_t *bp, BulletOwner_t owner, Vector2 position, Vector2 velocity, Vector2 hitSize, float damage, SpriteId_t sprite){
    if(!bp) return false;

    Bullet_t *b = (Bullet_t*)Pool_Acquire(&bp->pool);
    if (!b) return false;

    b->active = true;
    b->owner = owner;
    b->position = position;
    b->velocity = velocity;
    b->collisionSize = (Vector2){
        (hitSize.x > 0.0f) ? hitSize.x : BULLET_COLLISION_SIZE,
        (hitSize.y > 0.0f) ? hitSize.y : BULLET_COLLISION_SIZE
    };
    b->damage = damage;
    b->sprite = sprite;
    return true;
}

void BulletPool_Update(BulletPool_t *bp, float deltaTime){
    if (!bp || deltaTime < 0.0f) return;

    size_t capacity = Pool_Capacity(&bp->pool);
    for (size_t i = 0; i < capacity; ++i){
        Bullet_t *b = (Bullet_t*)Pool_Get(&bp->pool, i);
        if (!b || !b->active) continue;

        b->position.x += b->velocity.x * deltaTime; 
        b->position.y += b->velocity.y * deltaTime;
        
        float margin = 32.0f;
        if (b->position.y < -margin ||
            b->position.y > (float)GAMEPLAY_H + margin ||
            b->position.x < -margin ||
            b->position.x > (float)BASE_SCREEN_WIDTH + margin){
                Pool_Release(&bp->pool, b);
            }
    }
}

void BulletPool_Draw(BulletPool_t *bp, const RendererSystem_t *r){
    if (!bp || !r || !r->loaded) return;

    size_t capacity = Pool_Capacity(&bp->pool);
    for (size_t i = 0; i < capacity; ++i){
        const Bullet_t *b = (const Bullet_t*)Pool_Get(&bp->pool, i);
        if (!b || !b->active) continue;

        Rectangle srcRect = Renderer_GetSpriteRect(r, b->sprite);
        if (srcRect.width > 0.0f && srcRect.height > 0.0f){
            Renderer_DrawSprite(r, b->sprite, b->position, 1.0f, 0.0f, WHITE);
        }
        else{
            float sizePx = 32.0f * r->scale;
            Vector2 screenPos = { b->position.x * r->scale, b->position.y * r->scale};
            Color col = (b->owner == PLAYER_BULLET) ? GREEN : RED;
            DrawRectangleV(
                (Vector2){screenPos.x - sizePx * 0.5f, screenPos.y - sizePx * 0.5f},
                (Vector2){sizePx, sizePx}, col);
        }
    }
}

Rectangle Bullet_GetHitbox(const Bullet_t *b){
    if (!b) return (Rectangle){0.0f, 0.0f, 0.0f, 0.0f};

    return (Rectangle){
        b->position.x - b->collisionSize.x * 0.5f,
        b->position.y - b->collisionSize.y * 0.5f,
        b->collisionSize.x,
        b->collisionSize.y 
    };
}

