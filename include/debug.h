#ifndef NEBULA_DEBUG_H
#define NEBULA_DEBUG_H

#include <stdio.h>
#include <stdlib.h>

#ifdef NEBULA_DEBUG
    #define LOG_DEBUG(fmt, ...) printf("[NEBULA-DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
    #define LOG_DEBUG(fmt, ...) ((void)0)
#endif

#define LOG_ERROR(fmt, ...) fprintf(stderr, "[NEBULA-ERROR] " fmt "\n", ##__VA_ARGS__)

#define NEBULA_ASSERT(condition, msg) \
    do { \
        if (!(condition)) { \
            LOG_ERROR("Assertion failed: %s", msg); \
            abort(); \
        } \
    } while (0)

#endif /* NEBULA_DEBUG_H */
