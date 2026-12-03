// FUN_0205e8c4 - readable. matched: src/arm9/FUN_0205e8c4.c
/* Read the 4x4 clip matrix from the 3D geometry engine if idle, returning -1 while busy. */
#include "psz_nitro_arm_v4.h"

s32 G3X_GetClipMtx(void *mtx_out)
{
    if (G3X_IsGeometryBusy())
        return -1;
    MI_Copy64B(HW_REG_CLIPMTX_RESULT_PTR, mtx_out);
    return 0;
}
