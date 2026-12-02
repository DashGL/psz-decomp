// FUN_020bf230 - readable. matched: src/arm9/FUN_020bf230.c
/* Clear the occupancy flag for a 52-byte shape record inside the collision pool. */
#include <psz_engine_v4.h>

void Col2DPool_FreeShapeRecord(Col2DPool *pool, const void *record)
{
    s32 slot_idx = crt_sdiv(ENG4_PTR_SUB_BYTES(record, pool->shape_records), COL2D_POOL_SHAPE_STRIDE);

    pool->shape_used[slot_idx] = 0;
}
