#include "../include/nebula_alloc.h"
#include "../include/heap.h"
#include <string.h>

void* nebula_realloc(void* ptr, size_t size) {
    if (!ptr) return nebula_malloc(size);
    if (size == 0) {
        nebula_free(ptr);
        return NULL;
    }

    nebula_block_t* block = GET_BLOCK(ptr);
    if (block->size >= size) {
        /* Current block is already large enough */
        return ptr;
    }

    void* new_ptr = nebula_malloc(size);
    if (new_ptr) {
        memcpy(new_ptr, ptr, block->size);
        nebula_free(ptr);
    }
    return new_ptr;
}
