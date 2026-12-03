// FUN_0205d094 - readable. matched: src/arm9/FUN_0205d094.c
/* Assign VRAM banks A..G to Main 2D engine BG memory and release previously assigned BG banks. */
#include "psz_arm_tail_v1.h"

void GX_SetBankForBG(int bank_mask)
{
    g_GxVramBankWords[0] = (g_GxVramBankWords[0] | g_GxVramBankWords[1]) & ~AT1_U32(bank_mask);
    g_GxVramBankWords[1] = bank_mask;
    switch (bank_mask) {
    case 8:
        AT1_REG_VRAMCNT_D = 0x81;
        break;
    case 12:
        AT1_REG_VRAMCNT_D = 0x89;
    case 4:
        AT1_REG_VRAMCNT_C = 0x81;
        break;
    case 14:
        AT1_REG_VRAMCNT_D = 0x91;
    case 6:
        AT1_REG_VRAMCNT_C = 0x89;
    case 2:
        AT1_REG_VRAMCNT_B = 0x81;
        break;
    case 15:
        AT1_REG_VRAMCNT_D = 0x99;
    case 7:
        AT1_REG_VRAMCNT_C = 0x91;
    case 3:
        AT1_REG_VRAMCNT_B = 0x89;
    case 1:
        AT1_REG_VRAMCNT_A = 0x81;
        break;
    case 11:
        AT1_REG_VRAMCNT_A = 0x81;
        AT1_REG_VRAMCNT_B = 0x89;
        AT1_REG_VRAMCNT_D = 0x91;
        break;
    case 13:
        AT1_REG_VRAMCNT_D = 0x91;
    case 5:
        AT1_REG_VRAMCNT_A = 0x81;
        AT1_REG_VRAMCNT_C = 0x89;
        break;
    case 9:
        AT1_REG_VRAMCNT_A = 0x81;
        AT1_REG_VRAMCNT_D = 0x89;
        break;
    case 10:
        AT1_REG_VRAMCNT_B = 0x81;
        AT1_REG_VRAMCNT_D = 0x89;
        break;
    case 112:
        AT1_REG_VRAMCNT_G = 0x99;
    case 48:
        AT1_REG_VRAMCNT_F = 0x91;
    case 16:
        AT1_REG_VRAMCNT_E = 0x81;
        break;
    case 80:
        AT1_REG_VRAMCNT_G = 0x91;
        AT1_REG_VRAMCNT_E = 0x81;
        break;
    case 96:
        AT1_REG_VRAMCNT_G = 0x89;
    case 32:
        AT1_REG_VRAMCNT_F = 0x81;
        break;
    case 64:
        AT1_REG_VRAMCNT_G = 0x81;
        break;
    }
    GXi_DisableVramBanks(g_GxVramBankWords[0]);
}
