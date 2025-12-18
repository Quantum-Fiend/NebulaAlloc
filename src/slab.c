#include "../include/slab.h"
#include "../include/debug.h"
#include <windows.h>
#include <string.h>

/* Forward declaration and external OS alloc */
void* os_alloc(size_t size);

/**
 * @brief Allocates a new slab (a page) and populates its free list.
 */
static nebula_slab_t* slab_create(size_t obj_size) {
    void* page = os_alloc(NEBULA_PAGE_SIZE);
    if (!page) return NULL;

    nebula_slab_t* slab = (nebula_slab_t*)os_alloc(sizeof(nebula_slab_t));
    if (!slab) {
        /* Leak for now simplify */
        return NULL;
    }

    slab->obj_size = obj_size;
    slab->page_start = page;
    slab->num_objects = NEBULA_PAGE_SIZE / obj_size;
    slab->num_free = slab->num_objects;
    slab->next = NULL;

    /* Initialize free list within the page */
    nebula_slab_slot_t* head = (nebula_slab_slot_t*)page;
    nebula_slab_slot_t* curr = head;
    
    for (size_t i = 0; i < slab->num_objects - 1; i++) {
        curr->next = (nebula_slab_slot_t*)((char*)curr + obj_size);
        curr = curr->next;
    }
    curr->next = NULL;
    
    slab->free_list = head;
    
    LOG_DEBUG("Created new Slab for size %zu (%zu objects)", obj_size, slab->num_objects);
    return slab;
}

void slab_init_cache(nebula_slab_cache_t* cache, size_t obj_size) {
    cache->obj_size = obj_size;
    cache->slabs = NULL;
}

void* slab_alloc(nebula_slab_cache_t* cache) {
    nebula_slab_t* slab = cache->slabs;
    
    /* Find a slab with free slots */
    while (slab && slab->num_free == 0) {
        slab = slab->next;
    }

    if (!slab) {
        /* No slab found, create one */
        slab = slab_create(cache->obj_size);
        if (!slab) return NULL;
        slab->next = cache->slabs;
        cache->slabs = slab;
    }

    /* Pop from slab's free list */
    nebula_slab_slot_t* slot = slab->free_list;
    slab->free_list = slot->next;
    slab->num_free--;

#ifdef NEBULA_DEBUG
    memset(slot, 0xCC, cache->obj_size);
#endif

    return (void*)slot;
}

void slab_free(nebula_slab_cache_t* cache, void* ptr) {
    /* Find which slab this belongs to */
    nebula_slab_t* slab = cache->slabs;
    while (slab) {
        if (ptr >= slab->page_start && ptr < (void*)((char*)slab->page_start + NEBULA_PAGE_SIZE)) {
            /* It belongs to this slab */
#ifdef NEBULA_DEBUG
            memset(ptr, 0xDF, cache->obj_size);
#endif
            nebula_slab_slot_t* slot = (nebula_slab_slot_t*)ptr;
            slot->next = slab->free_list;
            slab->free_list = slot->next;
            slab->num_free++;
            return;
        }
        slab = slab->next;
    }
}
