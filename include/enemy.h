#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>
#include <stddef.h>
#include "raylib.h"
#include "pool.h"
#include "renderer.h"
#include "bullet.h"

#define ENEMY_POOL_SIZE 15
#define ENEMY_MIN_SPAWN_TIME 2.0f
#define ENEMY_MAX_SPAWN_TIME 5.0f

typedef enum EnemyType {
    ENEMY_TYPE_BASE,
    LAST_ENEMY
} EnemyType_t;

typedef struct EnemyConfig {
    EnemyType_t type;
    float health;
    float damage;
    int scoreValue;
    float speedY;
    Vector2 collisionSize;
    float fireMinTime;
    float fireMaxTime;
    float bulletSpeed;
    float bulletDamage;
    SpriteId_t sprite;
    SpriteId_t bulletSprite;
} EnemyConfig_t;

typedef struct Enemy{
    bool active;
    EnemyType_t type;
    Vector2 position;
    Vector2 velocity;
    Vector2 collisionSize;
    float health;
    float maxHealth;
    float damage;
    int score;
    float shootTimer;
    float bulletSpeed;
    float bulletDamage;
    SpriteId_t sprite;
    SpriteId_t bulletSprite;
} Enemy_t;

typedef struct EnemyPool{
    GenericPool_t pool;
    float spawnTimer;
    float spawnTimeMin;
    float spawnTimeMax;
} EnemyPool_t;

bool EnemyPool_Init(EnemyPool_t *ep, size_t capacity, float spawnMinTime, float spawnMaxTime);
void EnemyPool_Destroy(EnemyPool_t *ep);

EnemyConfig_t Enemy_GetConfig(EnemyType_t type);
bool EnemyPool_Spawn(EnemyPool_t *ep, EnemyType_t type, float x, float y);

void EnemyPool_Update(EnemyPool_t *ep, BulletPool_t *eb, float deltaTime);
void EnemyPool_Draw(const EnemyPool_t *ep, const RendererSystem_t *r);

int Enemy_ApplyDamage(EnemyPool_t *ep, Enemy_t *e, float amount);
Rectangle Enemy_GetHitbox(const Enemy_t *e);

#endif // ENEMY_H