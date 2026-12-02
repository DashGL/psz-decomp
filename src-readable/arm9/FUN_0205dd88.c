// FUN_0205dd88 - readable. matched: src/arm9/FUN_0205dd88.c
/* Disable texture palette VRAM banks for CPU access and return the prior bank mask. */
#include <psz_nns_g3d.h>

u32 GX_DisableBankForTexPltt(void)
{
    return GXi_DisableVramBankEx(GX_VRAM_SLOT_TEXPLTT_ADDR);
}
