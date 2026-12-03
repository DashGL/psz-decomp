// FUN_0205ce8c - readable. matched: src/arm9/FUN_0205ce8c.c
/* Configure main engine display mode, BG mode, and BG0 2D/3D select in REG_DISPCNT. */
#include "psz_nitro_arm_v4.h"

void GX_SetGraphicsMode(u32 disp_mode, u32 bg_mode, u32 bg0_2d_3d)
{
    u32 disp_on = g_GxDispOn;
    u32 prev_cnt = HW_REG_DISPCNT_MAIN;
    g_GxDispMode = disp_mode;
    if (!disp_on)
        disp_mode = 0;
    HW_REG_DISPCNT_MAIN = (prev_cnt & GX_DISPCNT_MODE_BG_MASK)
        | (disp_mode << GX_DISPCNT_DISPMODE_SHIFT)
        | bg_mode | (bg0_2d_3d << GX_DISPCNT_BG0_3D_SHIFT);
    if (!g_GxDispMode)
        g_GxDispOn = 0;
}
