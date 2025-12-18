#include "../include/nebula_alloc.h"
#include <stdio.h>
#include <windows.h>

#define NUM_THREADS 4
#define ALLOCS_PER_THREAD 100

DWORD WINAPI thread_func(LPVOID lpParam) {
    int id = (int)(intptr_t)lpParam;
    printf("Thread %d starting...\n", id);

    void* ptrs[ALLOCS_PER_THREAD];
    for (int i = 0; i < ALLOCS_PER_THREAD; i++) {
        ptrs[i] = nebula_malloc(64);
        if (ptrs[i]) {
            memset(ptrs[i], 0xAA, 64);
        }
    }

    for (int i = 0; i < ALLOCS_PER_THREAD; i++) {
        nebula_free(ptrs[i]);
    }

    printf("Thread %d finished.\n", id);
    return 0;
}

int main() {
    printf("Starting Multithreaded Test...\n");
    HANDLE threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        threads[i] = CreateThread(NULL, 0, thread_func, (LPVOID)(intptr_t)i, 0, NULL);
    }

    WaitForMultipleObjects(NUM_THREADS, threads, TRUE, INFINITE);

    for (int i = 0; i < NUM_THREADS; i++) {
        CloseHandle(threads[i]);
    }

    printf("Multithreaded Test Finished.\n");
    nebula_stats();
    return 0;
}
