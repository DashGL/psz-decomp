// FUN_0205ddd8 - readable. matched: src/arm9/FUN_0205ddd8.c
/* Disable sub-engine OBJ extended palette in REG_DB_DISPCNT and unmap its VRAM bank. */
#include "psz_nitro_arm_v4.h"

u32 GX_DisableBankForSubOBJExtPltt(void)
{
    HW_REG_DISPCNT_SUB &= ~GX_DISPCNT_OBJ_EXTPLTT_BIT;
    return GXi_DisableBank(g_GxVramSubObjExtPltt);
}
