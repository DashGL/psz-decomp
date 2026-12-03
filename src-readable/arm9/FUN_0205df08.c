// FUN_0205df08 - readable. matched: src/arm9/FUN_0205df08.c
/* Disable main-engine BG extended palette in REG_DISPCNT and return its VRAM banks to LCDC. */
#include "psz_nitro_arm_v4.h"

u32 GX_ResetBankForBGExtPltt(void)
{
    HW_REG_DISPCNT_MAIN &= ~GX_DISPCNT_BG_EXTPLTT_BIT;
    return GXi_ResetBank(g_GxVramBgExtPltt);
}
