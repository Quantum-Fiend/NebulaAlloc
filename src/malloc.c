#include "../include/nebula_alloc.h"
#include "../include/heap.h"
#include "../include/config.h"
#include "../include/debug.h"
#include <string.h>

/* Forward declarations */
nebula_arena_t* get_thread_arena();
void arena_lock(nebula_arena_t* arena);
void arena_unlock(nebula_arena_t* arena);
nebula_block_t* freelist_find(nebula_arena_t* arena, size_t size);
void freelist_remove(nebula_arena_t* arena, nebula_block_t* block);
void block_split(nebula_block_t* block, size_t size);
nebula_block_t* heap_grow(nebula_arena_t* arena, size_t size);
size_t align(size_t size);
void* os_alloc(size_t size);
void os_free(void* ptr, size_t size);

#define NEBULA_LARGE_LIMIT (2 * 1024 * 1024)

void* nebula_malloc(size_t size) {
    if (size == 0) return NULL;

    /* 0. Handle extremely large allocations directly via OS */
    if (size > NEBULA_LARGE_LIMIT) {
        LOG_DEBUG("Large allocation request (%zu), bypassing heap", size);
        /* Store size in a block header even for large allocs for free() to work */
        size_t total_size = size + sizeof(nebula_block_t);
        nebula_block_t* block = (nebula_block_t*)os_alloc(total_size);
        if (!block) return NULL;
        
        block->size = size;
        block->is_free = false;
        block->next = NULL;
        block->prev = NULL;
        #if NEBULA_ENABLE_CANARIES
        block->canary = NEBULA_CANARY_VALUE;
        #endif
        return block->data;
    }

    size = align(size);
    nebula_arena_t* arena = get_thread_arena();
    if (!arena) return NULL;

    arena_lock(arena);

    /* 0. Try Slab Allocator for small objects */
    if (size <= 128) {
        int slab_idx = -1;
        if (size <= 16) slab_idx = 0;
        else if (size <= 32) slab_idx = 1;
        else if (size <= 64) slab_idx = 2;
        else if (size <= 128) slab_idx = 3;

        if (slab_idx != -1) {
            void* ptr = slab_alloc(&arena->slab_caches[slab_idx]);
            if (ptr) {
                arena->total_allocated += size;
                arena_unlock(arena);
                LOG_DEBUG("nebula_malloc(%zu) returns Slab-pointer %p", size, ptr);
                return ptr;
            }
        }
    }

    /* 1. Try to find a block in segregated free lists */
    nebula_block_t* block = freelist_find(arena, size);

    if (block) {
        freelist_remove(arena, block);
    } else {
        /* 2. No suitable block found, grow the heap */
        block = heap_grow(arena, size);
        if (!block) {
            arena_unlock(arena);
            return NULL;
        }
    }

    /* 3. Split the block if it's too large */
    block_split(block, size);
    block->is_free = false;

    /* Update stats */
    arena->total_allocated += block->size;
    if (arena->total_allocated > arena->peak_allocated) {
        arena->peak_allocated = arena->total_allocated;
    }

    arena_unlock(arena);

#ifdef NEBULA_DEBUG
    /* Memory poisoning: Uninitialized data */
    memset(block->data, 0xCC, block->size);
#endif

    LOG_DEBUG("nebula_malloc(%zu) returns %p", size, (void*)block->data);
    return block->data;
}
