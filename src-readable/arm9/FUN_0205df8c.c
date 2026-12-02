// FUN_0205df8c - readable. matched: src/arm9/FUN_0205df8c.c
/* Reset ARM7 VRAM bank assignments and return the previously mapped bank mask. */
#include <psz_nns_g3d.h>

u32 GX_ResetBankForARM7(void)
{
    return GXi_ResetVramBank(GX_VRAM_SLOT_ARM7_ADDR);
}
