// FUN_0201d37c - readable. matched: src/arm9/FUN_0201d37c.c
/* Set the diffuse RGB color on every material in an NNS_G3d model resource. */
#include "psz_sdk_arm_v4.h"

void NNS_G3dMdlSetMdlDiffAll(NnsV4G3dResMdlHeader *res_mdl, u32 diff_rgb)
{
    u32 mat_idx;

    for (mat_idx = 0; mat_idx < res_mdl->num_mat; mat_idx++)
        NNS_V4_G3dMdlSetMdlDiff(res_mdl, mat_idx, diff_rgb);
}
