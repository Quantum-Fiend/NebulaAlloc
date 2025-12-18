#include "../include/nebula_alloc.h"
#include <stdio.h>
#include <string.h>

int main() {
    printf("Starting Basic Test for NebulaAlloc...\n");

    /* Test 1: Simple Malloc and Free */
    printf("Test 1: Simple Malloc and Free\n");
    char* ptr1 = (char*)nebula_malloc(100);
    if (ptr1) {
        printf("Successfully allocated 100 bytes at %p\n", (void*)ptr1);
        strcpy(ptr1, "Hello NebulaAlloc!");
        printf("Data: %s\n", ptr1);
        nebula_free(ptr1);
        printf("Successfully freed 100 bytes\n");
    } else {
        printf("Failed to allocate 100 bytes\n");
        return 1;
    }

    /* Test 2: Calloc */
    printf("\nTest 2: Calloc (Zero initialization)\n");
    int* ptr2 = (int*)nebula_calloc(10, sizeof(int));
    if (ptr2) {
        printf("Successfully allocated 10 ints at %p\n", (void*)ptr2);
        for(int i=0; i<10; i++) {
            if (ptr2[i] != 0) {
                printf("Error: Memory not zeroed at index %d\n", i);
                return 1;
            }
        }
        printf("All elements are zeroed\n");
        nebula_free(ptr2);
    }

    /* Test 3: Realloc */
    printf("\nTest 3: Realloc\n");
    char* ptr3 = (char*)nebula_malloc(50);
    strcpy(ptr3, "Short string");
    ptr3 = (char*)nebula_realloc(ptr3, 100);
    printf("Reallocated to 100 bytes. Data: %s\n", ptr3);
    nebula_free(ptr3);

    /* Test 4: Multiple Allocations & Statistics */
    printf("\nTest 4: Multiple Allocations\n");
    void* p[5];
    for(int i=0; i<5; i++) {
        p[i] = nebula_malloc((i+1) * 256);
    }
    nebula_stats();
    for(int i=0; i<5; i++) {
        nebula_free(p[i]);
    }
    nebula_stats();

    printf("\nBasic Test Completed Successfully!\n");
    return 0;
}
