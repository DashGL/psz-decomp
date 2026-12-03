// FUN_0205dfa0 - readable. matched: src/arm9/FUN_0205dfa0.c
/* Reset all VRAM banks currently mapped to LCDC mode and return the previous bank bitmask. */
#include "psz_nitro_arm_v5.h"

u32 GX_ResetBankForLCDC(void)
{
    return GXi_ResetBankCore(&g_GxVramState);
}
