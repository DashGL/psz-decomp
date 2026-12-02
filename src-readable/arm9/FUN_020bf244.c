// FUN_020bf244 - readable. matched: src/arm9/FUN_020bf244.c
/* Allocate the first unused 44-byte ColPayload slot from the 96-slot collision pool, or NULL. */
#include <psz_engine_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

void *ColPool_AllocPayload(ColPoolCpp *pool)
{
    for (int slot_idx = 0; slot_idx < COL_POOL_PAYLOAD_CAP; slot_idx++) {
        if (pool->payload_used[slot_idx] == 0) {
            pool->payload_used[slot_idx] = 1;
            return &pool->payloads[slot_idx];
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
