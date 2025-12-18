#include <stdio.h>
#include <stdlib.h>
#include "../include/nebula_alloc.h"
#include "../include/heap.h"

/* Forward declaration for arena access */
nebula_arena_t* get_thread_arena();

void print_fragmentation() {
    nebula_arena_t* arena = get_thread_arena();
    
    size_t free_memory = 0;
    int free_blocks = 0;
    
    for (int i = 0; i < NEBULA_NUM_SIZE_CLASSES; i++) {
        nebula_block_t* curr = arena->free_lists[i];
        while (curr) {
            free_memory += curr->size;
            free_blocks++;
            curr = curr->next;
        }
    }
    
    printf("\n--- Fragmentation Analysis ---\n");
    printf("Total Active Allocated: %zu bytes\n", arena->total_allocated);
    printf("Total Free in Lists:    %zu bytes (%d blocks)\n", free_memory, free_blocks);
    
    if (arena->total_allocated + free_memory > 0) {
        double ratio = (double)free_memory / (arena->total_allocated + free_memory);
        printf("Fragmentation Ratio (Free/Total): %.2f%%\n", ratio * 100);
    }
    printf("------------------------------\n");
}

int main() {
    printf("Running Fragmentation Test...\n");
    
    void* ptrs[100];
    
    /* Allocate 100 blocks of increasing size */
    for (int i = 0; i < 100; i++) {
        ptrs[i] = nebula_malloc((i + 1) * 64);
    }
    
    /* Free every second block to create holes */
    for (int i = 0; i < 100; i += 2) {
        nebula_free(ptrs[i]);
    }
    
    print_fragmentation();
    
    /* Cleanup remaining */
    for (int i = 1; i < 100; i += 2) {
        nebula_free(ptrs[i]);
    }
    
    printf("After cleanup:\n");
    print_fragmentation();
    
    return 0;
}
