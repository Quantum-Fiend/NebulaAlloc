#include "../include/nebula_alloc.h"
#include "../include/heap.h"
#include "../include/debug.h"
#include <string.h>

/* Forward declarations */
nebula_arena_t* get_thread_arena();
void arena_lock(nebula_arena_t* arena);
void arena_unlock(nebula_arena_t* arena);
void freelist_add(nebula_arena_t* arena, nebula_block_t* block);
nebula_block_t* block_coalesce(nebula_block_t* block);

void nebula_free(void* ptr) {
    if (!ptr) return;

    nebula_arena_t* arena = get_thread_arena();
    arena_lock(arena);

    /* Check if it's a slab pointer */
    for (int i = 0; i < NEBULA_NUM_SLAB_CLASSES; i++) {
        nebula_slab_t* slab = arena->slab_caches[i].slabs;
        while (slab) {
            if (ptr >= slab->page_start && ptr < (void*)((char*)slab->page_start + NEBULA_PAGE_SIZE)) {
                slab_free(&arena->slab_caches[i], ptr);
                arena->total_allocated -= arena->slab_caches[i].obj_size;
                arena_unlock(arena);
                LOG_DEBUG("nebula_free(%p) Slab-freed", ptr);
                return;
            }
            slab = slab->next;
        }
    }

    nebula_block_t* block = GET_BLOCK(ptr);
    
#if NEBULA_ENABLE_CANARIES
    if (block->canary != NEBULA_CANARY_VALUE) {
        LOG_ERROR("Heap corruption detected at %p (invalid canary)", ptr);
        abort();
    }
#endif

    if (block->is_free) {
        LOG_ERROR("Double free detected at %p", ptr);
        arena_unlock(arena);
        return;
    }

    block->is_free = true;
    arena->total_allocated -= block->size;

#ifdef NEBULA_DEBUG
    /* Memory poisoning: Freed data */
    memset(block->data, 0xDF, block->size);
#endif

    /* Coalesce and add to free list */
    nebula_block_t* merged = block_coalesce(block);
    freelist_add(arena, merged);

    arena_unlock(arena);
    LOG_DEBUG("nebula_free(%p) completed", ptr);
}
