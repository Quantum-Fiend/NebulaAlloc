#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/nebula_alloc.h"

#define NUM_ITERATIONS 1000000
#define MAX_ALLOC_SIZE 2048

double get_time() {
    return (double)clock() / CLOCKS_PER_SEC;
}

void bench_standard() {
    printf("Benchmarking standard library malloc/free...\n");
    void** ptrs = malloc(NUM_ITERATIONS * sizeof(void*));
    
    double start = get_time();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        ptrs[i] = malloc((rand() % MAX_ALLOC_SIZE) + 1);
    }
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        free(ptrs[i]);
    }
    double end = get_time();
    
    printf("Standard: %.4f seconds\n", end - start);
    free(ptrs);
}

void bench_nebula() {
    printf("Benchmarking NebulaAlloc...\n");
    void** ptrs = nebula_malloc(NUM_ITERATIONS * sizeof(void*));
    
    double start = get_time();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        ptrs[i] = nebula_malloc((rand() % MAX_ALLOC_SIZE) + 1);
    }
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        nebula_free(ptrs[i]);
    }
    double end = get_time();
    
    printf("NebulaAlloc: %.4f seconds\n", end - start);
    nebula_free(ptrs);
}

int main() {
    srand(time(NULL));
    printf("Performance Comparison (%d iterations)\n", NUM_ITERATIONS);
    printf("------------------------------------------\n");
    
    bench_standard();
    bench_nebula();
    
    return 0;
}
