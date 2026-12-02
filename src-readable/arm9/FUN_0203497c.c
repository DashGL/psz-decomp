// FUN_0203497c - readable. matched: src/arm9/FUN_0203497c.c
/* Clear active bit 0 on each present child in the collision pair. */
#include <psz_stage_col.h>

void StageColPair_ClearActiveBits(StageColPair *col_pair)
{
    int child_idx;
    for (child_idx = 0; child_idx < STAGE_COL_PAIR_COUNT; child_idx++) {
        StageColChild *child = col_pair->children[child_idx];
        if (child)
            child->flags &= ~1u;
    }
}
