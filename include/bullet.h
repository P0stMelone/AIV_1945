#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include "pool.h"
#include "renderer.h"
#include <stdbool.h>

#define BULLET_POOL_CAPACITY 30
#define BULLET_COLLISION_SIZE 7.0f

typedef enum BulletOwner{
    PLAYER_BULLET = 0,
    ENEMY_BULLET
} BulletOwner_t;

typedef struct Bullet{
    bool active;
    BulletOwner_t owner;
    Vector2 position;
    Vector2 velocity;
    Vector2 collisionSize;
    float damage;
    SpriteId_t sprite;
} Bullet_t;



typedef struct BulletPool{
    GenericPool_t pool;
} BulletPool_t;

bool BulletPool_Init(BulletPool_t *bp, size_t capacity);
void BulletPool_Destroy(BulletPool_t *bp);

bool BulletPool_Spawn(BulletPool_t *bp, BulletOwner_t owner, Vector2 position, Vector2 velocity, Vector2 hitSize, float damage, SpriteId_t sprite);

void BulletPool_Update(BulletPool_t *bp, float deltaTime);
void BulletPool_Draw(BulletPool_t *bp, const RendererSystem_t *r);

Rectangle Bullet_GetHitbox(const Bullet_t *b);
#endif // BULLET_H