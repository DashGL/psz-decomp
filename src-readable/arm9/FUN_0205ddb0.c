// FUN_0205ddb0 - readable. matched: src/arm9/FUN_0205ddb0.c
/* Disable sub-engine BG extended palette in REG_DB_DISPCNT and unmap its VRAM bank. */
#include "psz_nitro_arm_v4.h"

u32 GX_DisableBankForSubBGExtPltt(void)
{
    HW_REG_DISPCNT_SUB &= ~GX_DISPCNT_BG_EXTPLTT_BIT;
    return GXi_DisableBank(g_GxVramSubBgExtPltt);
}
