// FUN_0205dd50 - readable. matched: src/arm9/FUN_0205dd50.c
/* Disable main-engine OBJ extended palette in REG_DISPCNT and unmap its VRAM banks. */
#include "psz_nitro_arm_v4.h"

u32 GX_DisableBankForOBJExtPltt(void)
{
    HW_REG_DISPCNT_MAIN &= ~GX_DISPCNT_OBJ_EXTPLTT_BIT;
    return GXi_DisableBank(g_GxVramObjExtPltt);
}
