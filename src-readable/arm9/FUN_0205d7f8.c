// FUN_0205d7f8 - readable. matched: src/arm9/FUN_0205d7f8.c
/* Assign VRAM banks E/F/G to 3D texture palette slots and return unused banks to LCDC. */
#include "psz_nitro_arm_v5.h"

void GX_SetBankForTexPltt(u16 bank)
{
    g_GxVramState.lcdc = N5_U16(~bank & (g_GxVramState.lcdc | g_GxVramState.tex_pltt));
    g_GxVramState.tex_pltt = bank;
    switch (bank) {
    case 0:
        break;
    case 0x60:
        N5_REG_VRAMCNT_G = 0x8b;
    case 0x20:
        N5_REG_VRAMCNT_F = 0x83;
        break;
    case 0x40:
        N5_REG_VRAMCNT_G = 0x83;
        break;
    case 0x70:
        N5_REG_VRAMCNT_G = 0x9b;
    case 0x30:
        N5_REG_VRAMCNT_F = 0x93;
    case 0x10:
        N5_REG_VRAMCNT_E = 0x83;
        break;
    }
    GXi_EnableBanksForLCDC(g_GxVramState.lcdc);
}
