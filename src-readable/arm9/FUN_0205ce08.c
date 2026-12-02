// FUN_0205ce08 - readable. matched: src/arm9/FUN_0205ce08.c
/* Blank main 2D/3D display output while saving the current DISPCNT display mode. */
#include <psz_nns_g3d.h>

void GX_DispOff(void)
{
    u32 disp_cnt = NNS3D_REG_DISPCNT_MAIN;

    *g_GxDispOnFlagPtr = 0;
    *g_GxSavedDispModePtr = (disp_cnt & GX_DISPCNT_MODE_MASK) >> GX_DISPCNT_MODE_SHIFT;
    NNS3D_REG_DISPCNT_MAIN = disp_cnt & ~GX_DISPCNT_MODE_MASK;
}
