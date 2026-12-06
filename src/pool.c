#include "pool.h"
#include <stdlib.h>

bool Pool_Init(GenericPool_t *pool, size_t item_size, size_t capacity, PoolIsActive isActive, PoolSetActive setActive) {
    if (!pool || item_size == 0 || capacity == 0 || !isActive || !setActive) return false;

    *pool = (GenericPool_t){0};
    pool->isActive = isActive;
    pool->setActive = setActive;

    aiv_vector_init(&pool->storage, item_size);

    void *zero_item = calloc(1, item_size);
    if (!zero_item){
        Pool_Destroy(pool);
        return false;
    }

    for (size_t i = 0; i < capacity; ++i){
        size_t prevCount = pool->storage.count;
        aiv_vector_add(&pool->storage, zero_item);

        void *slot = aiv_vector_at(&pool->storage, i);
        pool->setActive(slot, false);
    }

    free(zero_item);
    return true;
}

void Pool_Destroy(GenericPool_t *pool){
    if (!pool) return;

    aiv_vector_destroy(&pool->storage);
    pool->storage.capacity = 0;
    pool->isActive = NULL;
    pool->setActive = NULL;
}

void *Pool_Acquire(GenericPool_t *pool){
    if (!pool || !pool->isActive || !pool->setActive || !pool->storage.items) return NULL;

    for (size_t i = 0; i < pool->storage.count; ++i){
        void *slot = aiv_vector_at(&pool->storage, i);
        if (!pool->isActive(slot)){
            pool->setActive(slot, true);
            return slot;
        }
    }

    return NULL;
}

void Pool_Release(GenericPool_t *pool, void *item){
    if (!pool || !item || !pool->setActive ) return;

    pool->setActive(item, false);
}

void *Pool_Get(const GenericPool_t *pool, size_t index){
    if (!pool || !pool->isActive || !pool->storage.items) return NULL;

    return aiv_vector_at((aiv_vector_t*)&pool->storage, index);
}

size_t Pool_Capacity(const GenericPool_t *pool){
    if (!pool) return 0;
    return pool->storage.count;
}

size_t Pool_ActiveCount(const GenericPool_t *pool){
    if (!pool || !pool->isActive || !pool->storage.items) return 0;

    size_t active = 0;
    for (size_t i = 0; i < pool->storage.count; ++i){
        const void *slot = aiv_vector_at((aiv_vector_t*)&pool->storage, i);
        if (pool->isActive(slot)) active++;
    }
    return active;
}