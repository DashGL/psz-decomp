// FUN_0201d3fc - readable. matched: src/arm9/FUN_0201d3fc.c
/* Set the fog enable flag on every material in an NNS_G3d model resource. */
#include "psz_sdk_arm_v4.h"

void NNS_G3dMdlSetMdlFogEnableFlagAll(NnsV4G3dResMdlHeader *res_mdl, u32 enable)
{
    u32 mat_idx;

    for (mat_idx = 0; mat_idx < res_mdl->num_mat; mat_idx++)
        NNS_V4_G3dMdlSetMdlFogEnable(res_mdl, mat_idx, enable);
}
