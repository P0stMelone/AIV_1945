#include "pool.h"
#include "player.h"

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

CLOVE_RUNNER()