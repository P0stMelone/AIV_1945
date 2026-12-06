#include "aiv_vector.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

aiv_vector_t aiv_vector_new() {
    aiv_vector_t v;
    v.count = 0;
    v.items = NULL;
    return v;
}

void aiv_vector_init(aiv_vector_t* v, size_t item_size) {
    v->count = 0;
    v->items = NULL;
    v->capacity = 0;
    v->item_size = item_size;
}

void aiv_vector_add(aiv_vector_t* vec, void* item) {
    if (vec->count == vec->capacity) 
    {
        size_t new_capacity = vec->capacity == 0 ? 8 : vec->capacity * 2;
        vec->items = realloc(vec->items, new_capacity * vec->item_size); 
        vec->capacity = new_capacity;
    }
    
    size_t index = vec->count;
    vec->count++;
    //vec->items = realloc(vec->items, vec->count * sizeof(void*));
    //NOTE: We should check for NULL (error on memory allocation)
    //vec->items[index] = item;

    // vec->items = realloc(vec->items, vec->count * vec->item_size);
    
    uint8_t *destin = (uint8_t *)vec->items + index * vec->item_size;
    
    memcpy(destin, item, vec->item_size);
}

void* aiv_vector_at(aiv_vector_t* vec, size_t index) {
    return (uint8_t *)vec->items + index * vec->item_size;
}


void aiv_vector_sort_bubble(aiv_vector_t* vec, int (*comparator)(void*, void*)) {
    void* temp = malloc(vec->item_size);

    for(size_t i = 0; i < vec->count; ++i) {

        for(size_t j = i + 1; j < vec->count; ++j) {
            uint8_t* items = (uint8_t*)vec->items;
            void* item_i = items + vec->item_size * i;
            void* item_j = items + vec->item_size * j;
            
            int comp = comparator(item_i, item_j);
            if (comp > 0) { 
                memcpy(temp, item_i, vec->item_size);
                memcpy(item_i, item_j, vec->item_size);
                memcpy(item_j, temp, vec->item_size);
            }
        }
    }
    free(temp);
}

void aiv_vector_destroy(aiv_vector_t* vec) {
    free(vec->items);
    vec->items = NULL;
    vec->count = 0;
    vec->item_size = 0;
}