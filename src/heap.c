#include "../include/heap.h"
#include "../include/config.h"
#include "../include/debug.h"

/* Forward declarations */
void* os_alloc(size_t size);
void freelist_add(nebula_arena_t* arena, nebula_block_t* block);

/**
 * @brief Grows the heap for an arena by requesting more memory from the OS.
 */
nebula_block_t* heap_grow(nebula_arena_t* arena, size_t size) {
    size_t request_size = (size + sizeof(nebula_block_t) > NEBULA_CHUNK_SIZE) 
                          ? (size + sizeof(nebula_block_t)) 
                          : NEBULA_CHUNK_SIZE;
    
    request_size = (request_size + NEBULA_PAGE_SIZE - 1) & ~(NEBULA_PAGE_SIZE - 1);

    LOG_DEBUG("Growing heap: requesting %zu bytes from OS", request_size);
    
    nebula_block_t* block = (nebula_block_t*)os_alloc(request_size);
    if (!block) return NULL;

    block->size = request_size - sizeof(nebula_block_t);
    block->is_free = true;
    block->next = NULL;
    block->prev = NULL;

#if NEBULA_ENABLE_CANARIES
    block->canary = NEBULA_CANARY_VALUE;
#endif

    LOG_DEBUG("New heap chunk @ %p, user size %zu", (void*)block, block->size);

    return block;
}
