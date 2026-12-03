// FUN_0205e8f4 - readable. matched: src/arm9/FUN_0205e8f4.c
/* Read the 3x3 directional vector matrix from the 3D geometry engine if idle, or -1 if busy. */
#include "psz_nitro_arm_v4.h"

s32 G3X_GetVectorMtx(void *mtx_out)
{
    if (G3X_IsGeometryBusy())
        return -1;
    MI_Copy36B(HW_REG_VECMTX_RESULT_PTR, mtx_out);
    return 0;
}
