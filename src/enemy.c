#include "enemy.h"
#include <stdlib.h>

static float Enemy_RandomFloat(float min, float max){
    return (float)GetRandomValue(min, max);
}

static bool Enemy_IsActive(const void *enemy){
    const Enemy_t *e = (const Enemy_t*)enemy;
    return e && e->active;
}

static void Enemy_SetActive(void *enemy, bool active){
    Enemy_t *e = (Enemy_t*)enemy;
    if (!e) return;

    if(!active) {
        *e = (Enemy_t){0};
    }
    else{
        e->active = true;
    }
}

static void Enemy_ResetPosition(Enemy_t *e, EnemyType_t type, float x, float y){
    EnemyConfig_t config = Enemy_GetConfig(type);

    e->active = true;
    e->type = type;
    e->position = (Vector2){x, y};
    e->velocity = (Vector2){0.0f, config.speedY};
    e->collisionSize = config.collisionSize;
    e->health = config.health;
    e->maxHealth = config.health;
    e->damage = config.damage;
    e->score = config.scoreValue;
    e->shootTimer = Enemy_RandomFloat(config.fireMinTime, config.fireMaxTime);
    e->bulletSpeed = config.bulletSpeed;
    e->bulletDamage = config.bulletDamage;
    e->sprite = config.sprite;
    e->bulletSprite = config.bulletSprite;
}

EnemyConfig_t Enemy_GetConfig(EnemyType_t type){
    switch (type){
        case ENEMY_TYPE_BASE:
        default:
            return(EnemyConfig_t){
                .type = ENEMY_TYPE_BASE,
                .health = 50.0f,
                .damage = 15.0f,
                .scoreValue = 20,
                .speedY = 150.0f,
                .collisionSize = (Vector2){28.0f,28.0f},
                .fireMinTime = 0.5f,
                .fireMaxTime = 1.5f,
                .bulletSpeed = 250.0f,
                .bulletDamage = 15.0f,
                .sprite = SPR_ENEMY_0,
                .bulletSprite = SPR_BULLET
            };
    }
}

bool EnemyPool_Init(EnemyPool_t *ep, size_t capacity, float spawnMinTime, float spawnMaxTime){
    if(!ep || capacity == 0) return false;

    *ep = (EnemyPool_t){0};
    ep->spawnTimeMin = ENEMY_MIN_SPAWN_TIME;
    ep->spawnTimeMax = ENEMY_MAX_SPAWN_TIME;
    ep->spawnTimer = Enemy_RandomFloat(ep->spawnTimeMin, ep->spawnTimeMax);

    return Pool_Init(&ep->pool, sizeof(Enemy_t), capacity, Enemy_IsActive, Enemy_SetActive);
}

void EnemyPool_Destroy(EnemyPool_t *ep){
    if (!ep) return;
    Pool_Destroy(&ep->pool);
}

bool EnemyPool_Spawn(EnemyPool_t *ep, EnemyType_t type, float x, float y){
    if (!ep) return false;

    Enemy_t *e = (Enemy_t*)Pool_Acquire(&ep->pool);
    if (!e) return false;

    Enemy_ResetPosition(e, type, x, y);
    return true;
}

static void Enemy_TryShoot(Enemy_t *e, BulletPool_t *b, float deltaTime){
    if (!e || !b) return;

    if (e->position.y < 0.0f || e->position.y > (float)GAMEPLAY_H) return;

    e->shootTimer -= deltaTime;
    if (e->shootTimer <= 0.0f){
        Vector2 muzzlePos = { e->position.x, e->position.y + e->collisionSize.y * 0.5f};
        Vector2 bulletVelocity = {0.0f, e->bulletSpeed};
        Vector2 bulletHit = {BULLET_COLLISION_SIZE, BULLET_COLLISION_SIZE};

        BulletPool_Spawn(b, ENEMY_BULLET, muzzlePos, bulletVelocity, bulletHit, e->bulletDamage, e->bulletSprite);

        EnemyConfig_t config = Enemy_GetConfig(e->type);
        e->shootTimer = Enemy_RandomFloat(config.fireMinTime, config.fireMaxTime);
    }
}

void EnemyPool_Update(EnemyPool_t *ep, BulletPool_t *eb, float deltaTime){
    if (!ep || deltaTime <= 0) return;

    ep->spawnTimer -= deltaTime;
    if (ep->spawnTimer <= 0.0f){
        float marginX = 32.0f;
        float minX = marginX;
        float maxX = (float)BASE_SCREEN_WIDTH - marginX;
        float spawnX = Enemy_RandomFloat(minX, maxX);
        float spawnY = -32.0f;

        EnemyPool_Spawn(ep, ENEMY_TYPE_BASE, spawnX, spawnY);
        ep->spawnTimer = Enemy_RandomFloat(ep->spawnTimeMin, ep->spawnTimeMax);
    }

    size_t capacity = Pool_Capacity(&ep->pool);
    for (size_t i = 0; i < capacity; ++i) {
        Enemy_t *e = (Enemy_t*) Pool_Get(&ep->pool, i);
        if (!e || !e->active) continue;

        e->position.x += e->velocity.x * deltaTime;
        e->position.y += e->velocity.y * deltaTime;

        Enemy_TryShoot(e, eb, deltaTime);

        if (e->position.y > (float)GAMEPLAY_H + 32.0f){
            float marginX = 32.0f;
            float respawnX = Enemy_RandomFloat(marginX, (float)BASE_SCREEN_WIDTH - marginX);
            Enemy_ResetPosition(e, e->type, respawnX, -32.0f);
        }
    }
}
void EnemyPool_Draw(const EnemyPool_t *ep, const RendererSystem_t *r){
    if (!ep || !r || !r->loaded) return;

    size_t capacity = Pool_Capacity(&ep->pool);
    for (size_t i = 0; i < capacity; ++i){
        const Enemy_t *e = (const Enemy_t*)Pool_Get(&ep->pool, i);
        if (!e || !e->active) continue;

        Rectangle source = Renderer_GetSpriteRect(r, e->sprite);
        Renderer_DrawSprite(r, e->sprite, e->position, 1.0f, 0.0f, WHITE);
    }
}

int Enemy_ApplyDamage(EnemyPool_t *ep, Enemy_t *e, float amount){
    if (!ep || !e || amount <= 0.0f) return 0;

    e->health -= amount;
    if(e->health <= 0.0f){
        int scoreGained = e->score;
        Pool_Release(&ep->pool, e);
        return scoreGained;
    }

    return 0;
}

Rectangle Enemy_GetHitbox(const Enemy_t *e){
    if (!e) return (Rectangle){0.0f, 0.0f, 0.0f, 0.0f};

    return (Rectangle){
        e->position.x - e->collisionSize.x * 0.5f,
        e->position.y - e->collisionSize.y * 0.5f,
        e->collisionSize.x,
        e->collisionSize.y
    };
}