// FUN_0205dd2c - readable. matched: src/arm9/FUN_0205dd2c.c
/* Disable main-engine BG extended palette in REG_DISPCNT and unmap its VRAM banks. */
#include "psz_nitro_arm_v4.h"

u32 GX_DisableBankForBGExtPltt(void)
{
    HW_REG_DISPCNT_MAIN &= ~GX_DISPCNT_BG_EXTPLTT_BIT;
    return GXi_DisableBank(g_GxVramBgExtPltt);
}
