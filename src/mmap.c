#include <windows.h>
#include "../include/debug.h"
#include "../include/config.h"

/**
 * @brief Requests memory from the OS using VirtualAlloc.
 */
void* os_alloc(size_t size) {
    void* ptr = VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!ptr) {
        LOG_ERROR("VirtualAlloc failed with error: %lu", GetLastError());
        return NULL;
    }
    return ptr;
}

/**
 * @brief Returns memory to the OS using VirtualFree.
 */
void os_free(void* ptr, size_t size) {
    if (!ptr) return;
    
    /* On Windows, VirtualFree with MEM_RELEASE must pass 0 as size and ptr must be base address */
    if (!VirtualFree(ptr, 0, MEM_RELEASE)) {
        LOG_ERROR("VirtualFree failed with error: %lu", GetLastError());
    }
}
