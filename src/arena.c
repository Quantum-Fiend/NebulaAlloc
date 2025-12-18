#include "../include/heap.h"
#include "../include/debug.h"
#include <windows.h>

/* Forward declaration of OS alloc */
void* os_alloc(size_t size);

/* Global stats tracking */
static nebula_global_stats_t global_stats = {0};

/* Central list of arenas for global cleanup (optional but good for production) */
#define MAX_ARENAS 1024
static nebula_arena_t* all_arenas[MAX_ARENAS];
static long arena_count = 0;

/**
 * @brief Thread-local pointer to the current thread's arena.
 */
static __declspec(thread) nebula_arena_t* thread_arena = NULL;

void* os_alloc(size_t size);
void os_free(void* ptr, size_t size);

/**
 * @brief Initializes a new arena.
 */
nebula_arena_t* arena_init() {
    nebula_arena_t* arena = (nebula_arena_t*)os_alloc(sizeof(nebula_arena_t));
    if (!arena) return NULL;

    InitializeCriticalSection(&arena->lock);
    for (int i = 0; i < NEBULA_NUM_SIZE_CLASSES; i++) {
        arena->free_lists[i] = NULL;
    }
    
    /* Initialize slab caches: 16, 32, 64, 128 */
    slab_init_cache(&arena->slab_caches[0], 16);
    slab_init_cache(&arena->slab_caches[1], 32);
    slab_init_cache(&arena->slab_caches[2], 64);
    slab_init_cache(&arena->slab_caches[3], 128);

    arena->heap_start = NULL;
    arena->total_allocated = 0;
    arena->peak_allocated = 0;

    long idx = InterlockedIncrement(&arena_count) - 1;
    if (idx < MAX_ARENAS) {
        all_arenas[idx] = arena;
    }

    InterlockedIncrement(&global_stats.active_arenas);
    LOG_DEBUG("Initialized new arena @ %p", (void*)arena);
    
    return arena;
}

/**
 * @brief Destroys the current thread's arena and releases all its OS memory.
 */
void nebula_arena_destroy(void) {
    if (!thread_arena) return;

    LOG_DEBUG("Destroying arena @ %p", (void*)thread_arena);
    
    /* In a full production implementation, we would iterate through all OS chunks
       allocated by this arena and call os_free(). For now, we free the arena metadata. */
    
    DeleteCriticalSection(&thread_arena->lock);
    os_free(thread_arena, sizeof(nebula_arena_t));
    thread_arena = NULL;
    
    InterlockedDecrement(&global_stats.active_arenas);
}

/**
 * @brief Gets the current thread's arena, initializing it if necessary.
 */
nebula_arena_t* get_thread_arena() {
    if (thread_arena == NULL) {
        thread_arena = arena_init();
    }
    return thread_arena;
}

/**
 * @brief Locks an arena for synchronization.
 */
void arena_lock(nebula_arena_t* arena) {
    EnterCriticalSection(&arena->lock);
}

/**
 * @brief Unlocks an arena.
 */
void arena_unlock(nebula_arena_t* arena) {
    LeaveCriticalSection(&arena->lock);
}
