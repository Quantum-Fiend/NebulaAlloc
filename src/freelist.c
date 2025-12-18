#include "../include/heap.h"
#include "../include/config.h"
#include "../include/debug.h"

/**
 * @brief Maps an allocation size to a size class index.
 */
int get_size_class(size_t size) {
    if (size <= 32) return 0;
    if (size <= 64) return 1;
    if (size <= 128) return 2;
    if (size <= 256) return 3;
    if (size <= 512) return 4;
    if (size <= 1024) return 5;
    if (size <= 2048) return 6;
    if (size <= 4096) return 7;
    if (size <= 8192) return 8;
    return 9; /* Large blocks */
}

/**
 * @brief Adds a block to the appropriate free list in an arena.
 */
void freelist_add(nebula_arena_t* arena, nebula_block_t* block) {
    if (!block || !block->is_free) return;
    
    int sc = get_size_class(block->size);
    LOG_DEBUG("Adding block @ %p (size %zu) to size class %d", (void*)block, block->size, sc);
    
    /* Simple LIFO push */
    block->next = arena->free_lists[sc];
    block->prev = NULL;
    
    if (arena->free_lists[sc]) {
        arena->free_lists[sc]->prev = block;
    }
    
    arena->free_lists[sc] = block;
}

/**
 * @brief Removes a block from its free list in an arena.
 */
void freelist_remove(nebula_arena_t* arena, nebula_block_t* block) {
    if (!block) return;
    
    int sc = get_size_class(block->size);
    LOG_DEBUG("Removing block @ %p from size class %d", (void*)block, sc);

    if (block->prev) {
        block->prev->next = block->next;
    } else {
        /* It was the head */
        arena->free_lists[sc] = block->next;
    }

    if (block->next) {
        block->next->prev = block->prev;
    }
}

/**
 * @brief Finds a suitable block in the segregated free lists.
 */
nebula_block_t* freelist_find(nebula_arena_t* arena, size_t size) {
    int start_sc = get_size_class(size);
    
    for (int sc = start_sc; sc < NEBULA_NUM_SIZE_CLASSES; sc++) {
        nebula_block_t* current = arena->free_lists[sc];
        while (current) {
            if (current->size >= size) {
                LOG_DEBUG("Found suitable block @ %p in size class %d", (void*)current, sc);
                return current;
            }
            current = current->next;
        }
    }
    
    return NULL;
}
