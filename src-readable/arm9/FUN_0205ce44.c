// FUN_0205ce44 - readable. matched: src/arm9/FUN_0205ce44.c
/* Restore main display output using the saved DISPCNT mode or normal graphics mode. */
#include <psz_nns_g3d.h>

void GX_DispOn(void)
{
    g_GxDispOnFlag = 1;
    if (g_GxSavedDispMode)
        NNS3D_REG_DISPCNT_MAIN = (NNS3D_REG_DISPCNT_MAIN & ~GX_DISPCNT_MODE_MASK)
                                 | (g_GxSavedDispMode << GX_DISPCNT_MODE_SHIFT);
    else
        NNS3D_REG_DISPCNT_MAIN |= GX_DISPCNT_MODE_NORMAL;
}
