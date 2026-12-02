// FUN_0205dd9c - readable. matched: src/arm9/FUN_0205dd9c.c
/* Disable clear-image VRAM banks for CPU access and return the prior bank mask. */
#include <psz_nns_g3d.h>

u32 GX_DisableBankForClearImage(void)
{
    return GXi_DisableVramBankEx(GX_VRAM_SLOT_CLRIMG_ADDR);
}
