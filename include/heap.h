#ifndef NEBULA_HEAP_H
#define NEBULA_HEAP_H

#include <windows.h>
#include "block.h"
#include "slab.h"

/**
 * @brief Arena structure for thread-local allocation.
 */
typedef struct nebula_arena {
    CRITICAL_SECTION lock;      /* Lock for this arena (fallback for thread contention) */
    nebula_block_t* free_lists[NEBULA_NUM_SIZE_CLASSES]; /* Segregated free lists */
    nebula_slab_cache_t slab_caches[NEBULA_NUM_SLAB_CLASSES]; /* Cache for fixed sizes */
    nebula_block_t* heap_start; /* Start of the heap for this arena */
    size_t total_allocated;     /* Stats: total currently allocated */
    size_t peak_allocated;      /* Stats: peak allocation reached */
} nebula_arena_t;

/* Global statistics */
typedef struct nebula_global_stats {
    size_t total_mmap_calls;    /* Number of VirtualAlloc calls */
    size_t total_mmap_bytes;    /* Total bytes requested from OS */
    long active_arenas;         /* Number of active thread arenas */
} nebula_global_stats_t;

#endif /* NEBULA_HEAP_H */
