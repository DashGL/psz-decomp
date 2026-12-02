// FUN_020bf278 - readable. matched: src/arm9/FUN_020bf278.c
/* Mark the collision pool slot corresponding to a non-NULL ColPayload pointer as free. */
#include <psz_engine_ext.h>

void ColPool_FreePayload(ColPool *pool, ColPayload *rec)
{
    if (rec) {
        u32 slot_idx = EXT_POOL_RECORD_IDX(pool, rec);

        pool->payload_used[slot_idx] = 0;
    }
}
