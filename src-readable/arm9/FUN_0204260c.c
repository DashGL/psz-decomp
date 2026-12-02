// FUN_0204260c - readable. matched: src/arm9/FUN_0204260c.c
/* Copy cached joint 4x3 and 3x3 matrices for joint_idx into out_mtx43 and out_mtx33. */
#include <psz_model3d.h>

s32 Model3D_GetJointMatrices(Model3D *model, u32 joint_idx, MtxFx43 *out_mtx43, MtxFx33 *out_mtx33)
{
    if (joint_idx < model->joint_mtx_count) {
        MtxFx43 *mtx43_table = model->joint_mtx43;

        if (mtx43_table && model->joint_mtx33) {
            if (out_mtx43)
                *out_mtx43 = mtx43_table[joint_idx];
            if (out_mtx33)
                *out_mtx33 = model->joint_mtx33[joint_idx];
            return 1;
        }
    }
    return 0;
}
