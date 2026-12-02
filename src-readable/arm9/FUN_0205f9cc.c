// FUN_0205f9cc - readable. matched: src/arm9/FUN_0205f9cc.c
/* Switch texture palette VRAM banks to LCDC and look up the palette LCDC base address. */
#include <psz_nns_g3d.h>

void GX_BeginLoadTexPltt(void)
{
    u32 bank_mask = GX_DisableBankForTexPltt();
    u32 base_block = g_GxTexPlttBaseTable[NNS3D_S32_VAL(bank_mask) >> 4];

    g_GxTexPlttState.tex_pltt_bank = bank_mask;
    g_GxTexPlttState.tex_pltt_base = base_block << 12;
}
