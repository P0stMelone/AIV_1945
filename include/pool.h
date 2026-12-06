#ifndef POOL_H
#define POOL_H

#include "aiv_vector.h"
#include <stdbool.h>
#include <stddef.h>

typedef bool (*PoolIsActive)(const void *item);
typedef void (*PoolSetActive)(void *item, bool active);

typedef struct GenericPool {
    aiv_vector_t storage;
    PoolIsActive isActive;
    PoolSetActive setActive;
} GenericPool_t;

bool Pool_Init(GenericPool_t *pool, size_t item_size, size_t capacity, PoolIsActive isActive, PoolSetActive setActive);
void Pool_Destroy(GenericPool_t *pool);

/// @brief Look for a free slot, set to active and return a pointer to the element
void *Pool_Acquire(GenericPool_t *pool);

/// @brief Set to active = false an item
void Pool_Release(GenericPool_t *pool, void *item);

/// @brief Return the element in position `index` (NULL if out of range)
void *Pool_Get(const GenericPool_t *pool, size_t index);

/// @brief return the capacity of the pool
size_t Pool_Capacity(const GenericPool_t *pool);

/// @brief return the count of active elements
size_t Pool_ActiveCount(const GenericPool_t *pool);

#endif // POOL_H