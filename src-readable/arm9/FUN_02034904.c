// FUN_02034904 - readable. matched: src/arm9/FUN_02034904.c
/* Update heading and Y-rotation matrix from the sin/cos LUT on both optional collision children. */
#include <psz_stage_col.h>

void StageColPair_SetHeading(StageColPair *col_pair, u16 yaw)
{
    int child_idx;
    for (child_idx = 0; child_idx < STAGE_COL_PAIR_COUNT; child_idx++) {
        StageColChild *child = col_pair->children[child_idx];
        if (child) {
            int lut_idx;
            child->heading = STAGE_MASK_U16(yaw);
            lut_idx = child->heading >> 4;
            StageMtx_SetRotY(child->rot_mtx, g_StageSinCosLut[lut_idx * 2], g_StageSinCosLut[lut_idx * 2 + 1]);
        }
    }
}
