// FUN_0205d324 - readable. matched: src/arm9/FUN_0205d324.c
/* Assign the requested VRAM bank combination to Main Engine OBJ memory and release prior banks. */
#include "psz_nitro_arm_v5.h"

void GX_SetBankForOBJ(s32 bank)
{
    g_GxVramState.lcdc = (g_GxVramState.lcdc | g_GxVramState.obj) & ~bank;
    g_GxVramState.obj = bank;
    switch (bank) {
    case 0:
        break;
    case 0x03:
        N5_REG_VRAMCNT_B = 0x8a;
    case 0x01:
        N5_REG_VRAMCNT_A = 0x82;
        break;
    case 0x02:
        N5_REG_VRAMCNT_B = 0x82;
        break;
    case 0x70:
        N5_REG_VRAMCNT_G = 0x9a;
    case 0x30:
        N5_REG_VRAMCNT_F = 0x92;
    case 0x10:
        N5_REG_VRAMCNT_E = 0x82;
        break;
    case 0x50:
        N5_REG_VRAMCNT_G = 0x92;
        N5_REG_VRAMCNT_E = 0x82;
        break;
    case 0x60:
        N5_REG_VRAMCNT_G = 0x8a;
    case 0x20:
        N5_REG_VRAMCNT_F = 0x82;
        break;
    case 0x40:
        N5_REG_VRAMCNT_G = 0x82;
        break;
    }
    GXi_EnableBanksForLCDC(g_GxVramState.lcdc);
}
