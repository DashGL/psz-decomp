// FUN_0205e9d8 - readable. matched: src/arm9/FUN_0205e9d8.c
/* Read the position/vector matrix stack depth from REG_GXSTAT when the stack is not busy. */
#include <psz_nns_g3d.h>

s32 G3X_GetMtxStackLevelPV(u32 *out_level)
{
    vu32 *gxstat = NNS3D_REG_GXSTAT_PTR;

    if (*gxstat & G3X_GXSTAT_MTX_BUSY_BIT)
        return -1;
    *out_level = (*gxstat & G3X_GXSTAT_PV_LEVEL_MASK) >> G3X_GXSTAT_PV_LEVEL_SHIFT;
    return 0;
}
