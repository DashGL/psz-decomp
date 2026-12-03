// FUN_0205df2c - readable. matched: src/arm9/FUN_0205df2c.c
/* Disable main-engine OBJ extended palette in REG_DISPCNT and return its VRAM banks to LCDC. */
#include "psz_nitro_arm_v4.h"

u32 GX_ResetBankForOBJExtPltt(void)
{
    HW_REG_DISPCNT_MAIN &= ~GX_DISPCNT_OBJ_EXTPLTT_BIT;
    return GXi_ResetBank(g_GxVramObjExtPltt);
}
