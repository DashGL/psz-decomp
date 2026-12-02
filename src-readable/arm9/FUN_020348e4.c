// FUN_020348e4 - readable. matched: src/arm9/FUN_020348e4.c
/* Copy a 3D world position into every active collider handle in a collider pair. */
#include <psz_stage_v2.h>

void StageColPair_SetPosition(StageColPair *col_pair, const VecFx32 *pos)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < STAGE_COL_PAIR_COUNT; slot_idx++) {
        StageColHandle *handle = col_pair->handles[slot_idx];
        if (handle) {
            handle->pos.x = pos->x;
            handle->pos.y = pos->y;
            handle->pos.z = pos->z;
        }
    }
}
