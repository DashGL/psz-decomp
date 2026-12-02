// FUN_0205e7dc - readable. matched: src/arm9/FUN_0205e7dc.c
/* Clear matrix stack overflow flags, drain both matrix stacks, and load identity matrices. */
#include <psz_nns_g3d.h>

void G3X_ResetMtxStack(void)
{
    u32 pv_level;
    u32 pj_level;

    NNS3D_REG_GXSTAT |= G3X_GXSTAT_MTX_OVERFLOW_BIT;
    while (G3X_GetMtxStackLevelPV(&pv_level)) {}
    while (G3X_GetMtxStackLevelPJ(&pj_level)) {}
    NNS3D_REG_MTX_MODE = G3_MTXMODE_TEXTURE;
    NNS3D_REG_MTX_IDENTITY = 0;
    NNS3D_REG_MTX_MODE = G3_MTXMODE_PROJECTION;
    if (pj_level)
        NNS3D_REG_MTX_POP = pj_level;
    NNS3D_REG_MTX_MODE = G3_MTXMODE_POSITION_VECTOR;
    NNS3D_REG_MTX_POP = pv_level;
    NNS3D_REG_MTX_IDENTITY = 0;
}
