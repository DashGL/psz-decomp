// FUN_0205df78 - readable. matched: src/arm9/FUN_0205df78.c
/* Reset clear-image VRAM bank assignments and return the previously mapped bank mask. */
#include <psz_nns_g3d.h>

u32 GX_ResetBankForClearImage(void)
{
    return GXi_ResetVramBank(GX_VRAM_SLOT_CLRIMG_ADDR);
}
