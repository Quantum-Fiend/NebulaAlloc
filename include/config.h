#ifndef NEBULA_CONFIG_H
#define NEBULA_CONFIG_H

#include <stddef.h>

/* Alignment (Cache line alignment is preferred for high performance) */
#define NEBULA_ALIGNMENT 64

/* Minimum allocation size */
#define NEBULA_MIN_BLOCK_SIZE 16

/* Allocation threshold for using mmap (VirtualAlloc directly) vs Small Heap */
#define NEBULA_LARGE_ALLOC_THRESHOLD (128 * 1024)

/* Number of segregated free lists classes */
#define NEBULA_NUM_SIZE_CLASSES 10

/* Page size for Windows (typically 4KB) */
#define NEBULA_PAGE_SIZE 4096

/* Default Heap chunk size to request from OS */
#define NEBULA_CHUNK_SIZE (1024 * 1024) 

/* Canary bytes for overflow detection */
#define NEBULA_CANARY_VALUE 0xDEADBEEF
#define NEBULA_ENABLE_CANARIES 1

#endif /* NEBULA_CONFIG_H */
