#ifndef NEBULA_ALLOC_H
#define NEBULA_ALLOC_H

#include <stddef.h>

#ifdef _WIN32
  #ifdef NEBULA_DLL_EXPORT
    #define NEBULA_API __declspec(dllexport)
  #else
    #define NEBULA_API __declspec(dllimport)
  #endif
#else
  #define NEBULA_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Allocates size bytes and returns a pointer to the allocated memory.
 */
NEBULA_API void* nebula_malloc(size_t size);

/**
 * @brief Frees the memory space pointed to by ptr.
 */
NEBULA_API void nebula_free(void* ptr);

/**
 * @brief Allocates memory for an array of nmemb elements of size bytes each and
 * returns a pointer to the allocated memory. The memory is set to zero.
 */
NEBULA_API void* nebula_calloc(size_t nmemb, size_t size);

/**
 * @brief Changes the size of the memory block pointed to by ptr to size bytes.
 */
NEBULA_API void* nebula_realloc(void* ptr, size_t size);

/**
 * @brief Prints allocator statistics to stdout.
 */
NEBULA_API void nebula_stats(void);

/**
 * @brief Explicitly destroys the current thread's arena and releases OS memory.
 */
NEBULA_API void nebula_arena_destroy(void);

#ifdef __cplusplus
}
#endif

#endif /* NEBULA_ALLOC_H */
