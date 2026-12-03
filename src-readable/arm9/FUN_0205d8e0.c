// FUN_0205d8e0 - readable. matched: src/arm9/FUN_0205d8e0.c
/* Assign VRAM banks A..D to the 3D clear image / depth buffer and toggle DISP3DCNT bit 14. */
#include "psz_nitro_arm_v5.h"

void GX_SetBankForClearImage(s32 bank)
{
    g_GxVramState.lcdc = N5_U16((g_GxVramState.lcdc | g_GxVramState.clear_image) & ~bank);
    g_GxVramState.clear_image = N5_U16(bank);
    switch (bank) {
    case 0x03:
        N5_REG_VRAMCNT_A = 0x93;
    case 0x02:
        N5_REG_VRAMCNT_B = 0x9b;
        N5_REG_DISP3DCNT |= GX_DISP3DCNT_CLEAR_IMG_BIT;
        break;
    case 0x0c:
        N5_REG_VRAMCNT_C = 0x93;
    case 0x08:
        N5_REG_VRAMCNT_D = 0x9b;
        N5_REG_DISP3DCNT |= GX_DISP3DCNT_CLEAR_IMG_BIT;
        break;
    case 0:
        N5_REG_DISP3DCNT &= ~GX_DISP3DCNT_CLEAR_IMG_BIT;
        break;
    case 0x01:
        N5_REG_VRAMCNT_A = 0x9b;
        N5_REG_DISP3DCNT |= GX_DISP3DCNT_CLEAR_IMG_BIT;
        break;
    case 0x04:
        N5_REG_VRAMCNT_C = 0x9b;
        N5_REG_DISP3DCNT |= GX_DISP3DCNT_CLEAR_IMG_BIT;
        break;
    }
    GXi_EnableBanksForLCDC(g_GxVramState.lcdc);
}
