#include <windows.h>
#include "../include/nebula_alloc.h"
#include "../include/debug.h"

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    switch (fdwReason) {
        case DLL_PROCESS_ATTACH:
            LOG_DEBUG("NebulaAlloc DLL loaded");
            break;

        case DLL_THREAD_ATTACH:
            /* Arena will be lazily initialized on first malloc */
            break;

        case DLL_THREAD_DETACH:
            LOG_DEBUG("Thread exit: cleaning up NebulaAlloc arena");
            nebula_arena_destroy();
            break;

        case DLL_PROCESS_DETACH:
            LOG_DEBUG("NebulaAlloc DLL unloaded");
            /* Here we could iterate all_arenas and clean up if lpvReserved is NULL */
            break;
    }
    return TRUE;
}
