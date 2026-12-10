#include "collision.h"

static CollisionTag_t Bullet_GetCollisionTag(const Bullet_t *b){
    if (!b) return COLL_TAG_NONE;
    return (b->owner == PLAYER_BULLET) ? COLL_TAG_PLAYER_BULLET : COLL_TAG_ENEMY_BULLET;
}

static void Collision_SpawnVfx(Collision_t *game, int vfxType, Vector2 position){
    if (game && game->onVFX){
        game->onVFX(game->vfxData, vfxType, position);
    }
}

static void CollisionHandle_EnemyVsPlayer(Collision_t *game, Enemy_t *e){
    if (!game || !game->player || !e || !e->active) return;
    if (game->player->controlDisabled) return;

    Vector2 enemyPos = e->position;
    Player_ApplyDamage(game->player, e->damage);
    Pool_Release(&game->enemyPool->pool, e);
    Collision_SpawnVfx(game, COLL_VFX_DESTROY, enemyPos);
}

static void CollisionHandle_EnemyBulletVsPlayer(Collision_t *game, Bullet_t *eb){
    if (!game || !game->player || !eb || !eb->active) return;
    if (game->player->controlDisabled) return;

    Vector2 hitPos = eb->position;
    
    Player_ApplyDamage(game->player, eb->damage);
    Pool_Release(&game->bulletPool->pool, eb);
    Collision_SpawnVfx(game, COLL_VFX_HIT, hitPos);
}

static void CollisionHandle_PlayerBulletVsEnemy(Collision_t *game, Bullet_t *pb, Enemy_t *e){
    if (!game || !pb || !pb->active || !e->active) return;
    
    Vector2 hitPos = pb->position;
    Vector2 enemyPos = e->position;
    float damage = pb->damage;

    Pool_Release(&game->bulletPool->pool, pb);
    Collision_SpawnVfx(game, COLL_VFX_HIT, hitPos);

    int score = Enemy_ApplyDamage(game->enemyPool, e, damage);
    if (score > 0){
        *game->score += score;
        Collision_SpawnVfx(game, COLL_VFX_DESTROY, enemyPos);
    }
}

static void CollisionHandle_BulletVsBullet(Collision_t *game, Bullet_t *pb, Bullet_t *eb){
    if (!game || !pb || !eb || !pb->active || !eb->active) return;

    Vector2 hitPos = {
        ((pb->position.x + eb->position.x) * 0.5f),
        ((pb->position.y + eb->position.y) * 0.5f)
    };
    Pool_Release(&game->bulletPool->pool, eb);
    Pool_Release(&game->bulletPool->pool, pb);
    Collision_SpawnVfx(game, COLL_VFX_HIT, hitPos);
}

void Collision_Update(Collision_t *gameData){
    if(!gameData || !gameData->bulletPool || !gameData->enemyPool || !gameData->player) return;

    size_t bulletCapacity = Pool_Capacity(&gameData->bulletPool->pool);
    size_t enemyCapacity = Pool_Capacity(&gameData->enemyPool->pool);
    Rectangle playerBox = Player_GetHitBox(gameData->player);

    // Enemy <=> Player
    for (size_t i = 0; i < enemyCapacity; ++i){
        Enemy_t *e = (Enemy_t*)Pool_Get(&gameData->enemyPool->pool, i);
        if (!e || !e->active) continue;

        if (CheckCollisionRecs(Enemy_GetHitbox(e), playerBox))
            CollisionHandle_EnemyVsPlayer(gameData, e);
    }

    // E_Bullet => Player, P_Bullet => Enemy, P_Bullet <=> E_Bullet
    for (size_t i = 0; i < bulletCapacity; ++i){
        Bullet_t *b1 = (Bullet_t*)Pool_Get(&gameData->bulletPool->pool, i);
        if (!b1 || !b1->active) continue;;

        CollisionTag_t tag1 = Bullet_GetCollisionTag(b1);
        Rectangle rect1 = Bullet_GetHitbox(b1);

        if (tag1 == COLL_TAG_ENEMY_BULLET){
            if (CheckCollisionRecs(rect1, playerBox)){
                CollisionHandle_EnemyBulletVsPlayer(gameData, b1);
                continue;
            }
        }
        else if (tag1 == COLL_TAG_PLAYER_BULLET){
            bool hit = false;

            //P_Bullet => Enemy
            for (size_t j = 0; j < enemyCapacity; ++j){
                Enemy_t *e = (Enemy_t*)Pool_Get(&gameData->enemyPool->pool, j);
                if (!e || !e->active) continue;

                if (CheckCollisionRecs(rect1, Enemy_GetHitbox(e))){
                    CollisionHandle_PlayerBulletVsEnemy(gameData, b1, e);
                    hit = true;
                    break;
                }
            }
            if (hit) continue;

            //P_Bullet <=> E_Bullet
            for (size_t k = 0; k < bulletCapacity; ++k){
                if (k == i) continue;
                Bullet_t *b2 = (Bullet_t*)Pool_Get(&gameData->bulletPool->pool, k);
                if (!b2 || !b2->active) continue;

                if (Bullet_GetCollisionTag(b2) == COLL_TAG_ENEMY_BULLET){
                    if (CheckCollisionRecs(rect1, Bullet_GetHitbox(b2))){
                        CollisionHandle_BulletVsBullet(gameData, b1, b2);
                        break;
                    }
                }
            }
        }

    }
}