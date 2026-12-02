// FUN_02034948 - readable. matched: src/arm9/FUN_02034948.c
/* Apply a collision transform to every present child's transform target in the collision pair. */
#include <psz_stage_col.h>

void StageColPair_ApplyTransform(StageColPair *col_pair, void *transform)
{
    int child_idx;
    for (child_idx = 0; child_idx < STAGE_COL_PAIR_COUNT; child_idx++) {
        StageColChild *child = col_pair->children[child_idx];
        if (child && child->transform_target)
            StageCol_ApplyTransform(child->transform_target, transform);
    }
}
