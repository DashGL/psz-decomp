// FUN_0205dfdc - readable. matched: src/arm9/FUN_0205dfdc.c
/* Disable sub-engine BG extended palette in REG_DB_DISPCNT and return its VRAM bank to LCDC. */
#include "psz_nitro_arm_v4.h"

u32 GX_ResetBankForSubBGExtPltt(void)
{
    HW_REG_DISPCNT_SUB &= ~GX_DISPCNT_BG_EXTPLTT_BIT;
    return GXi_ResetBank(g_GxVramSubBgExtPltt);
}
