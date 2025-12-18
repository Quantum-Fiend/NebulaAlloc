#ifndef NEBULA_BLOCK_H
#define NEBULA_BLOCK_H

#include <stddef.h>
#include <stdbool.h>
#include "config.h"

/**
 * @brief Block metadata stored before the user memory.
 */
typedef struct nebula_block {
    size_t size;                /* Size of the user memory (not including metadata) */
    bool is_free;               /* Metadata flag */
    struct nebula_block* next;  /* Next block in the heap (physical or free list) */
    struct nebula_block* prev;  /* Previous block in the heap (physical or free list) */
    
#if NEBULA_ENABLE_CANARIES
    unsigned int canary;        /* Canary for overflow detection */
#endif
    
    char data[];                /* Start of user memory */
} nebula_block_t;

/* Helper to get block from user pointer */
#define GET_BLOCK(ptr) ((nebula_block_t*)((char*)(ptr) - offsetof(nebula_block_t, data)))

/* Helper to align sizes */
static inline size_t align(size_t size) {
    return (size + NEBULA_ALIGNMENT - 1) & ~(NEBULA_ALIGNMENT - 1);
}

#endif /* NEBULA_BLOCK_H */
