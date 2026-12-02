// FUN_0205dd74 - readable. matched: src/arm9/FUN_0205dd74.c
/* Disable texture image VRAM banks for CPU access and return the prior bank mask. */
#include <psz_nns_g3d.h>

u32 GX_DisableBankForTex(void)
{
    return GXi_DisableVramBank(GX_VRAM_SLOT_TEX_ADDR);
}
