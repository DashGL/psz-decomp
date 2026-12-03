// FUN_0205e744 - readable. matched: src/arm9/FUN_0205e744.c
/* Clear GX matrix stack overflow flags, pop projection/position-vector stacks, and load identities. */
#include "psz_nitro_arm_v5.h"

void G3X_ResetMtxStack(void)
{
    s32 pv_level;
    s32 pj_level;
    N5_REG_GXSTAT |= GX_GXSTAT_MTX_OVERFLOW_BIT;
    while (G3X_GetMtxStackLevelPV(&pv_level)) {
    }
    while (G3X_GetMtxStackLevelPJ(&pj_level)) {
    }
    N5_REG_G3_MTX_MODE = G3_MTXMODE_TEXTURE;
    N5_REG_G3_MTX_IDENTITY = 0;
    N5_REG_G3_MTX_MODE = G3_MTXMODE_PROJECTION;
    if (pj_level)
        N5_REG_G3_MTX_POP = pj_level;
    N5_REG_G3_MTX_IDENTITY = 0;
    N5_REG_G3_MTX_MODE = G3_MTXMODE_POSITION_VECTOR;
    N5_REG_G3_MTX_POP = pv_level;
    N5_REG_G3_MTX_IDENTITY = 0;
}
