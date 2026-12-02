// FUN_0205f7e4 - readable. matched: src/arm9/FUN_0205f7e4.c
/* Switch texture VRAM banks to LCDC and look up the LCDC base and slot geometry. */
#include <psz_nns_g3d.h>

void GX_BeginLoadTex(void)
{
    u32 bank_mask = GX_DisableBankForTex();
    u32 base_block = g_GxTexLoadModeTable[bank_mask].base_block;
    u32 slot_size = g_GxTexLoadModeTable[bank_mask].slot_size;
    u32 slot_stride = g_GxTexLoadModeTable[bank_mask].slot_stride;

    g_GxTexLoadState.tex_bank = bank_mask;
    g_GxTexLoadState.tex_vram_base = base_block << 12;
    g_GxTexLoadState.tex_slot_size = slot_size << 12;
    g_GxTexLoadState.tex_slot_stride = slot_stride << 12;
}
