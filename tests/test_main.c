#define CLOVE_SUITE_NAME AIV1945
#define CLOVE_IMPLEMENTATION
#include "clove-unit.h"

#include "pool.h"

// Pool test (GenericPool_t)

typedef struct DummyItem {
    bool active;
    int value;
} DummyItem_t;

bool Dummy_IsActive(const void *item){
    const DummyItem_t *d = (const DummyItem_t*)item;
    return d && d->active;
}

void Dummy_SetActive(void *item, bool active){
    DummyItem_t *d = (DummyItem_t*)item;
    if (!d) return;
    if (!active){
        *d = (DummyItem_t){0};
    }
    else{
        d->active = true;
    }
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

    CLOVE_IS_TRUE(Pool_Init(&pool, sizeof(DummyItem_t), 4, Dummy_IsActive, Dummy_SetActive));
    
    Pool_Destroy(&pool);
}

CLOVE_TEST(POOL_INIT_SUCC_Compare_Capacity){
    GenericPool_t pool = {0};

    CLOVE_IS_TRUE(Pool_Init(&pool, sizeof(DummyItem_t), 4, Dummy_IsActive, Dummy_SetActive));
    CLOVE_ULLONG_EQ(4, Pool_Capacity(&pool));
    
    Pool_Destroy(&pool);
}
CLOVE_TEST(POOL_INIT_SUCC_Compare_Active_Count){
    GenericPool_t pool = {0};

    CLOVE_IS_TRUE(Pool_Init(&pool, sizeof(DummyItem_t), 4, Dummy_IsActive, Dummy_SetActive));
    CLOVE_ULLONG_EQ(0, Pool_ActiveCount(&pool));
    
    Pool_Destroy(&pool);
}




CLOVE_RUNNER()