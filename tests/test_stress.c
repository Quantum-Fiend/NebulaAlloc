#include "../include/nebula_alloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALLOCS 1000
#define MAX_SIZE 4096

int main() {
    printf("Starting Stress Test (1M pointers churn simulation)...\n");
    srand(time(NULL));

    void* ptrs[NUM_ALLOCS] = {0};

    for (int i = 0; i < 10000; i++) {
        int idx = rand() % NUM_ALLOCS;
        if (ptrs[idx]) {
            nebula_free(ptrs[idx]);
            ptrs[idx] = NULL;
        } else {
            size_t size = (rand() % MAX_SIZE) + 1;
            ptrs[idx] = nebula_malloc(size);
        }
    }

    /* Cleanup */
    for (int i = 0; i < NUM_ALLOCS; i++) {
        if (ptrs[i]) nebula_free(ptrs[i]);
    }

    printf("Stress Test Finished.\n");
    nebula_stats();
    return 0;
}
