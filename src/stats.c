#include "../include/nebula_alloc.h"
#include "../include/heap.h"
#include <stdio.h>

/* Forward declarations */
nebula_arena_t* get_thread_arena();

void nebula_stats(void) {
    nebula_arena_t* arena = get_thread_arena();
    
    printf("\n--- NebulaAlloc Statistics ---\n");
    printf("Arena Address:    %p\n", (void*)arena);
    printf("Total Allocated:  %zu bytes\n", arena->total_allocated);
    printf("Peak Allocated:   %zu bytes\n", arena->peak_allocated);
    
    printf("\nSegregated Free Lists:\n");
    for (int i = 0; i < NEBULA_NUM_SIZE_CLASSES; i++) {
        int count = 0;
        nebula_block_t* curr = arena->free_lists[i];
        while (curr) {
            count++;
            curr = curr->next;
        }
        printf("Class %d: %d blocks\n", i, count);
    }
    printf("------------------------------\n\n");
}
