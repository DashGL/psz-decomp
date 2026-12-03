// FUN_0205d620 - readable. matched: src/arm9/FUN_0205d620.c
/* Assign VRAM banks A..D to 3D texture slots, toggle DISP3DCNT texture enable, and disable released banks. */
#include "psz_arm_tail_v1.h"

void GX_SetBankForTex(u32 bank_mask)
{
    g_GxVramBankWords[0] = (g_GxVramBankWords[0] | g_GxVramBankWords[4]) & ~bank_mask;
    g_GxVramBankWords[4] = bank_mask;
    if (!bank_mask)
        AT1_REG_DISP3DCNT &= 0xcffe;
    else {
        AT1_REG_DISP3DCNT = (AT1_REG_DISP3DCNT & ~0x3000u) | 1;
        switch (bank_mask) {
        case 5:
            AT1_REG_VRAMCNT_A = 0x83;
            AT1_REG_VRAMCNT_C = 0x8b;
            break;
        case 9:
            AT1_REG_VRAMCNT_A = 0x83;
            AT1_REG_VRAMCNT_D = 0x8b;
            break;
        case 10:
            AT1_REG_VRAMCNT_B = 0x83;
            AT1_REG_VRAMCNT_D = 0x8b;
            break;
        case 11:
            AT1_REG_VRAMCNT_A = 0x83;
            AT1_REG_VRAMCNT_B = 0x8b;
            AT1_REG_VRAMCNT_D = 0x93;
            break;
        case 13:
            AT1_REG_VRAMCNT_A = 0x83;
            AT1_REG_VRAMCNT_C = 0x8b;
            AT1_REG_VRAMCNT_D = 0x93;
            break;
        case 8:
            AT1_REG_VRAMCNT_D = 0x83;
            break;
        case 12:
            AT1_REG_VRAMCNT_D = 0x8b;
        case 4:
            AT1_REG_VRAMCNT_C = 0x83;
            break;
        case 14:
            AT1_REG_VRAMCNT_D = 0x93;
        case 6:
            AT1_REG_VRAMCNT_C = 0x8b;
        case 2:
            AT1_REG_VRAMCNT_B = 0x83;
            break;
        case 15:
            AT1_REG_VRAMCNT_D = 0x9b;
        case 7:
            AT1_REG_VRAMCNT_C = 0x93;
        case 3:
            AT1_REG_VRAMCNT_B = 0x8b;
        case 1:
            AT1_REG_VRAMCNT_A = 0x83;
            break;
        }
    }
    GXi_DisableVramBanks(g_GxVramBankWords[0]);
}
