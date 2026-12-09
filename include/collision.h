#ifndef COLLISION_H
#define COLLISION_H

#include <stdbool.h>
#include <stddef.h>
#include "raylib.h"
#include "pool.h"
#include "player.h"
#include "bullet.h"
#include "enemy.h"

typedef enum CollisionTag{
    COLL_TAG_NONE = 0,
    COLL_TAG_PLAYER,
    COLL_TAG_ENEMY,
    COLL_TAG_PLAYER_BULLET,
    COLL_TAG_ENEMY_BULLET
} CollisionTag_t;

typedef void (*CollisionVFX)(void *data, int vfxType, Vector2 position);


//Not including vfx.h but using constant to notify the vfx
#define COLL_VFX_HIT 0
#define COLL_VFX_DESTROY 1

typedef struct Collision{
    Player_t *player;
    EnemyPool_t *enemyPool;
    BulletPool_t *bulletPool;
    int *score;
    CollisionVFX onVFX;
    void *vfxData;
} Collision_t;

void Collision_Update(Collision_t *gameData);

#endif // COLLISION_H