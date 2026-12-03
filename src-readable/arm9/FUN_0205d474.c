// FUN_0205d474 - readable. matched: src/arm9/FUN_0205d474.c
/* Assign VRAM banks E/F/G to Main Engine BG extended palettes and update DISPCNT bit 30. */
#include "psz_nitro_arm_v5.h"

void GX_SetBankForBGExtPltt(s32 bank)
{
    g_GxVramState.lcdc = (g_GxVramState.lcdc | g_GxVramState.bg_ext_pltt) & ~bank;
    g_GxVramState.bg_ext_pltt = bank;
    switch (bank) {
    case 0x10:
        N5_REG_DISPCNT |= GX_DISPCNT_BG_EXT_PLTT_BIT;
        N5_REG_VRAMCNT_E = 0x84;
        break;
    case 0x40:
        N5_REG_DISPCNT |= GX_DISPCNT_BG_EXT_PLTT_BIT;
        N5_REG_VRAMCNT_G = 0x8c;
        break;
    case 0x60:
        N5_REG_VRAMCNT_G = 0x8c;
    case 0x20:
        N5_REG_VRAMCNT_F = 0x84;
        N5_REG_DISPCNT |= GX_DISPCNT_BG_EXT_PLTT_BIT;
        break;
    case 0:
        N5_REG_DISPCNT &= ~GX_DISPCNT_BG_EXT_PLTT_BIT;
        break;
    }
    GXi_EnableBanksForLCDC(g_GxVramState.lcdc);
}
