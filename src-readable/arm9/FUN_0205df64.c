// FUN_0205df64 - readable. matched: src/arm9/FUN_0205df64.c
/* Reset texture palette VRAM bank assignments and return the previously mapped bank mask. */
#include <psz_nns_g3d.h>

u32 GX_ResetBankForTexPltt(void)
{
    return GXi_ResetVramBank(GX_VRAM_SLOT_TEXPLTT_ADDR);
}
