// FUN_0205dfb4 - readable. matched: src/arm9/FUN_0205dfb4.c
/* Reset sub-screen BG VRAM bank assignments and return the previously mapped bank mask. */
#include <psz_nns_g3d.h>

u32 GX_ResetBankForSubBG(void)
{
    return GXi_ResetVramBank(GX_VRAM_SLOT_SUB_BG_ADDR);
}
