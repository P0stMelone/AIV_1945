#include "pool.h"
#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include "collision.h"

#define NOGDI
#define NOUSER
#define CLOVE_SUITE_NAME AIV1945
#define CLOVE_IMPLEMENTATION
#include "clove-unit.h"

// Pool tests (GenericPool_t)

typedef struct DummyItem {
    bool active;
    int value;
} DummyItem_t;

static bool Dummy_IsActive(const void *item){
    const DummyItem_t *d = (const DummyItem_t*)item;
    return d && d->active;
}

static void Dummy_SetActive(void *item, bool active){
    DummyItem_t *d = (DummyItem_t*)item;
    if (!d) return;
    if (!active){
        *d = (DummyItem_t){0};
    }
    else{
        d->active = true;
    }
}

static bool CreateDummyPool(GenericPool_t *pool, size_t capacity){
    return Pool_Init(pool, sizeof(DummyItem_t), capacity, Dummy_IsActive, Dummy_SetActive);
}

static int vfxCall = 0;
static int sVfxType = -1;

static bool SOnVfx(void *data, int vfxType, Vector2 position){
    (void)data;
    (void)position;
    vfxCall++;
    sVfxType = vfxType;
    return true;
}



CLOVE_TEST(POOL_INIT_FAIL_Missing_Pool){
    GenericPool_t pool = {0};

    CLOVE_IS_FALSE(Pool_Init(NULL, sizeof(DummyItem_t), 4, Dummy_IsActive, Dummy_SetActive));
}

CLOVE_TEST(POOL_INIT_FAIL_Missing_Item_Size){
    GenericPool_t pool = {0};

    CLOVE_IS_FALSE(Pool_Init(&pool, 0, 4, Dummy_IsActive, Dummy_SetActive));
}

CLOVE_TEST(POOL_INIT_FAIL_Missing_capacity){
    GenericPool_t pool = {0};

    CLOVE_IS_FALSE(Pool_Init(&pool, sizeof(DummyItem_t), 0, Dummy_IsActive, Dummy_SetActive));
}

CLOVE_TEST(POOL_INIT_FAIL_Missing_function){
        GenericPool_t pool = {0};

    CLOVE_IS_FALSE(Pool_Init(&pool, sizeof(DummyItem_t), 4, NULL, Dummy_SetActive));
}

CLOVE_TEST(POOL_INIT_SUCC_Init_Pool){
    GenericPool_t pool = {0};

    CLOVE_IS_TRUE(CreateDummyPool(&pool, 4));
    
    Pool_Destroy(&pool);
}

CLOVE_TEST(POOL_INIT_SUCC_Compare_Capacity){
    GenericPool_t pool = {0};

    CLOVE_IS_TRUE(CreateDummyPool(&pool, 4));
    CLOVE_ULLONG_EQ(4, Pool_Capacity(&pool));
    
    Pool_Destroy(&pool);
}

CLOVE_TEST(POOL_INIT_SUCC_Compare_Active_Count){
    GenericPool_t pool = {0};

    CLOVE_IS_TRUE(CreateDummyPool(&pool, 4));
    CLOVE_ULLONG_EQ(0, Pool_ActiveCount(&pool));
    
    Pool_Destroy(&pool);
}

CLOVE_TEST(POOL_OPERATION_Acquire){
    GenericPool_t pool = {0};
    CLOVE_IS_TRUE(CreateDummyPool(&pool, 2));

    DummyItem_t *a = (DummyItem_t*)Pool_Acquire(&pool);
    DummyItem_t *b = (DummyItem_t*)Pool_Acquire(&pool);
    DummyItem_t *c = (DummyItem_t*)Pool_Acquire(&pool);

    CLOVE_NOT_NULL(a);
    CLOVE_NOT_NULL(b);
    CLOVE_NULL(c);

    CLOVE_ULLONG_EQ(2, Pool_ActiveCount(&pool));

    Pool_Destroy(&pool);
}

CLOVE_TEST(POOL_OPERATION_Release){
    GenericPool_t pool = {0};
    CLOVE_IS_TRUE(CreateDummyPool(&pool, 2));

    DummyItem_t *a = (DummyItem_t*)Pool_Acquire(&pool);
    DummyItem_t *b = (DummyItem_t*)Pool_Acquire(&pool);
    CLOVE_NOT_NULL(a);
    CLOVE_NOT_NULL(b);

    Pool_Release(&pool, a);
    CLOVE_ULLONG_EQ(1, Pool_ActiveCount(&pool));

    Pool_Destroy(&pool);
}

// Player tests (Player_t)

CLOVE_TEST(PLAYER_INIT_SUCC_Default){
    Player_t p = {0};
    Player_Init(&p, (Vector2){100.0f, 200.0f});

    CLOVE_FLOAT_EQ(100.0f, p.position.x);
    CLOVE_FLOAT_EQ(200.0f, p.position.y);
    CLOVE_INT_EQ(3, p.lives);
    CLOVE_FLOAT_EQ(100.0f, p.energy);
    CLOVE_FLOAT_EQ(100.0f, p.maxEnergy);
    CLOVE_IS_TRUE(p.visible);
    CLOVE_IS_FALSE(p.controlDisabled);
}

CLOVE_TEST(PLAYER_DAMAGE_Lose_Energy){
    Player_t p = {0};
    Player_Init(&p, (Vector2){100.0f, 200.0f});

    Player_ApplyDamage(&p, 40.0f);
    
    CLOVE_FLOAT_EQ(60.0f, p.energy);
    CLOVE_INT_EQ(3, p.lives);
    CLOVE_IS_FALSE(p.controlDisabled);
}

CLOVE_TEST(PLAYER_DAMAGE_Lose_Life){
    Player_t p = {0};
    Player_Init(&p, (Vector2){100.0f, 200.0f});

    Player_ApplyDamage(&p, 100.0f);
    
    CLOVE_INT_EQ(2, p.lives);
    CLOVE_FLOAT_EQ(100.0f, p.energy);
    CLOVE_IS_TRUE(p.controlDisabled);
}

// Bullet Tests (BulletPool_t)

CLOVE_TEST(BULLET_INIT_FAIL_Missing_Capacity){
    BulletPool_t bp = {0};
    CLOVE_IS_FALSE(BulletPool_Init(&bp, 0));
}

CLOVE_TEST(BULLET_INIT_SUCC_Init_BulletPool){
    BulletPool_t bp = {0};
    CLOVE_IS_TRUE(BulletPool_Init(&bp, 8));
    CLOVE_ULLONG_EQ(8, Pool_Capacity(&bp.pool));
    BulletPool_Destroy(&bp);    
}

CLOVE_TEST(BULLET_UPDATE_Move_And_OutOfBounds_Release){
    BulletPool_t bp = {0};
    CLOVE_IS_TRUE(BulletPool_Init(&bp, 8));
    CLOVE_IS_TRUE(BulletPool_Spawn(&bp, PLAYER_BULLET, (Vector2){50.0f, 100.0f},
        (Vector2){0.0f, -200.0f}, (Vector2){8.0f, 8.0f}, 1.0f, SPR_BULLET));

    BulletPool_Update(&bp, 0.1f);
    Bullet_t *b = (Bullet_t*)Pool_Get(&bp.pool, 0);
    CLOVE_FLOAT_EQ(80.0f, b->position.y);
    
    BulletPool_Update(&bp, 10.0f);
    CLOVE_ULLONG_EQ(0, Pool_ActiveCount(&bp.pool));

    BulletPool_Destroy(&bp);
}

// Enemy tests (EnemyPool_t)
// Not testing the init is always the pool test

CLOVE_TEST(ENEMY_Kill_Return_Score){
    EnemyPool_t ep = {0};
    CLOVE_IS_TRUE(EnemyPool_Init(&ep, 4, 1.0f, 2.0f));
    CLOVE_IS_TRUE(EnemyPool_Spawn(&ep, ENEMY_TYPE_BASE, 100.0f, 50.0f));

    Enemy_t *e = (Enemy_t*)Pool_Get(&ep.pool, 0);
    CLOVE_INT_EQ(0, Enemy_ApplyDamage(&ep, e, 10.0f));
    CLOVE_IS_TRUE(e->active);

    CLOVE_INT_EQ(20, Enemy_ApplyDamage(&ep, e, 100.0f));
    CLOVE_IS_FALSE(e->active);

    EnemyPool_Destroy(&ep);
}

// Collision test (Collision_Update)

CLOVE_TEST(COLLISION_Enemy_Vs_Player){
    Player_t player = {0};
    BulletPool_t bp = {0};
    EnemyPool_t ep = {0};
    Player_Init(&player, (Vector2){150.0f, 150.0f});
    EnemyPool_Init(&ep, 4, 1.0f, 4.0f);
    BulletPool_Init(&bp, 4);
    EnemyPool_Spawn(&ep, ENEMY_TYPE_BASE, 150.0f, 150.0f);

    int score = 0;
    Collision_t coll = {&player, &ep, &bp, &score, SOnVfx, NULL};
    Collision_Update(&coll);

    CLOVE_FLOAT_EQ(85.0f, player.energy);
    CLOVE_ULLONG_EQ(0, Pool_ActiveCount(&ep.pool));
    CLOVE_INT_EQ(1, vfxCall);
    CLOVE_INT_EQ(COLL_VFX_DESTROY, sVfxType);

    EnemyPool_Destroy(&ep);
    BulletPool_Destroy(&bp);
}

CLOVE_RUNNER()