// FUN_0205e6b0 - readable. matched: src/arm9/FUN_0205e6b0.c
/* Wait for the 3D geometry engine to finish, clear error flags, reset matrix stack and defaults. */
#include "psz_nitro_arm_v4.h"

void G3X_Reset(void)
{
    Vu32 *gx_stat = &HW_REG_GXSTAT_VOL;
    Vu16 *disp3d_cnt = &HW_REG_DISP3DCNT_VOL;
    while (G3X_IsGeometryBusy()) {}
    *gx_stat = *gx_stat | G3X_GXSTAT_MTX_ERR_BIT;
    *disp3d_cnt = *disp3d_cnt | G3X_DISP3DCNT_LIST_RAM_OVF_BIT;
    *disp3d_cnt = *disp3d_cnt | G3X_DISP3DCNT_LINE_BUF_OVF_BIT;
    G3X_ResetMtxStack();
    HW_REG_G3_POLYGON_ATTR = G3X_DEFAULT_POLYGON_ATTR;
    HW_REG_G3_TEXIMAGE_PARAM = 0;
    HW_REG_G3_PLTT_BASE = 0;
}
