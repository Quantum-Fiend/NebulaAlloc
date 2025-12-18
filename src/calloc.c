#include "../include/nebula_alloc.h"
#include <string.h>

void* nebula_calloc(size_t nmemb, size_t size) {
    size_t total = nmemb * size;
    if (nmemb != 0 && total / nmemb != size) {
        /* Overflow */
        return NULL;
    }

    void* ptr = nebula_malloc(total);
    if (ptr) {
        memset(ptr, 0, total);
    }
    return ptr;
}
