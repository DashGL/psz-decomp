// FUN_0205dee0 - readable. matched: src/arm9/FUN_0205dee0.c
/* Reset main BG VRAM bank assignments and return the previously mapped bank mask. */
#include <psz_nns_g3d.h>

u32 GX_ResetBankForBG(void)
{
    return GXi_ResetVramBank(GX_VRAM_SLOT_BG_ADDR);
}
