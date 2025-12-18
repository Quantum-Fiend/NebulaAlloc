#include "../include/block.h"
#include "../include/debug.h"
#include <string.h>

/**
 * @brief Splits a block into two if the remaining space is large enough.
 * @param block The block to split.
 * @param size The requested size for the first block (after split).
 */
void block_split(nebula_block_t* block, size_t size) {
    size_t total_size = block->size;
    size_t metadata_size = sizeof(nebula_block_t);
    size_t needed = size + metadata_size + NEBULA_MIN_BLOCK_SIZE;

    if (total_size >= needed) {
        /* Calculate position of new block */
        nebula_block_t* new_block = (nebula_block_t*)((char*)block->data + size);
        
        new_block->size = total_size - size - metadata_size;
        new_block->is_free = true;
        new_block->next = block->next;
        new_block->prev = block;
        
#if NEBULA_ENABLE_CANARIES
        new_block->canary = NEBULA_CANARY_VALUE;
#endif

        if (block->next) {
            block->next->prev = new_block;
        }
        
        block->next = new_block;
        block->size = size;
        
        LOG_DEBUG("Split block @ %p: first part size %zu, second part size %zu", 
                  (void*)block, block->size, new_block->size);
    }
}

/**
 * @brief Merges a block with its next neighbor if both are free.
 * @param block The block to coalesce.
 * @return The coalesced block.
 */
nebula_block_t* block_coalesce(nebula_block_t* block) {
    if (!block || !block->is_free) return block;

    /* Merge with next */
    if (block->next && block->next->is_free) {
        LOG_DEBUG("Coalescing block @ %p with next @ %p", (void*)block, (void*)block->next);
        
        block->size += sizeof(nebula_block_t) + block->next->size;
        block->next = block->next->next;
        
        if (block->next) {
            block->next->prev = block;
        }
    }

    /* Merge with prev */
    if (block->prev && block->prev->is_free) {
        LOG_DEBUG("Coalescing block @ %p with prev @ %p", (void*)block, (void*)block->prev);
        
        nebula_block_t* prev_block = block->prev;
        prev_block->size += sizeof(nebula_block_t) + block->size;
        prev_block->next = block->next;
        
        if (block->next) {
            block->next->prev = prev_block;
        }
        
        block = prev_block;
    }

    return block;
}
