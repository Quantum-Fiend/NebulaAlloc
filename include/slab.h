#ifndef NEBULA_SLAB_H
#define NEBULA_SLAB_H

#include <stddef.h>
#include <stdbool.h>
#include "config.h"

/* Common object sizes for slabs */
#define NEBULA_MAX_SLAB_OBJ_SIZE 128
#define NEBULA_NUM_SLAB_CLASSES 4 /* 16, 32, 64, 128 */

typedef struct nebula_slab_slot {
    struct nebula_slab_slot* next;
} nebula_slab_slot_t;

typedef struct nebula_slab {
    size_t obj_size;
    size_t num_objects;
    size_t num_free;
    nebula_slab_slot_t* free_list;
    void* page_start;
    struct nebula_slab* next;
} nebula_slab_t;

typedef struct nebula_slab_cache {
    nebula_slab_t* slabs;
    size_t obj_size;
} nebula_slab_cache_t;

/* Public Slab API */
void slab_init_cache(nebula_slab_cache_t* cache, size_t obj_size);
void* slab_alloc(nebula_slab_cache_t* cache);
void slab_free(nebula_slab_cache_t* cache, void* ptr);

#endif /* NEBULA_SLAB_H */
