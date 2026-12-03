// FUN_0205e004 - readable. matched: src/arm9/FUN_0205e004.c
/* Disable sub-engine OBJ extended palette in REG_DB_DISPCNT and return its VRAM bank to LCDC. */
#include "psz_nitro_arm_v4.h"

u32 GX_ResetBankForSubOBJExtPltt(void)
{
    HW_REG_DISPCNT_SUB &= ~GX_DISPCNT_OBJ_EXTPLTT_BIT;
    return GXi_ResetBank(g_GxVramSubObjExtPltt);
}
