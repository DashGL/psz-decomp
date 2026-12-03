// FUN_0205d574 - readable. matched: src/arm9/FUN_0205d574.c
/* Assign VRAM bank F or G to Main Engine OBJ extended palettes and update DISPCNT bit 31. */
#include "psz_nitro_arm_v5.h"

void GX_SetBankForOBJExtPltt(s32 bank)
{
    g_GxVramState.lcdc = N5_U16(~bank & (g_GxVramState.lcdc | g_GxVramState.obj_ext_pltt));
    g_GxVramState.obj_ext_pltt = N5_U16(bank);
    switch (bank) {
    case 0x20:
        N5_REG_DISPCNT |= GX_DISPCNT_OBJ_EXT_PLTT_BIT;
        N5_REG_VRAMCNT_F = 0x85;
        break;
    case 0x40:
        N5_REG_DISPCNT |= GX_DISPCNT_OBJ_EXT_PLTT_BIT;
        N5_REG_VRAMCNT_G = 0x85;
        break;
    case 0:
        N5_REG_DISPCNT &= ~GX_DISPCNT_OBJ_EXT_PLTT_BIT;
        break;
    }
    GXi_EnableBanksForLCDC(g_GxVramState.lcdc);
}
