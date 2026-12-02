// FUN_0205f41c - readable. matched: src/arm9/FUN_0205f41c.c
/* Switch main BG extended palette VRAM banks to LCDC and record the base address for loading. */
#include <psz_nns_g3d.h>

void GX_BeginLoadBGExtPltt(void)
{
    s32 bank_mask = GX_DisableBankForBGExtPltt();

    g_GxExtPlttState.bg_bank = bank_mask;
    switch (bank_mask) {
    case 0:
        break;
    case GX_VRAM_BANK_E:
        g_GxExtPlttState.bg_vram_base = NNS3D_VRAM_LCDC_E_BASE;
        g_GxExtPlttState.bg_offset_bias = 0;
        break;
    case GX_VRAM_BANK_G:
        g_GxExtPlttState.bg_vram_base = NNS3D_VRAM_LCDC_G_BASE;
        g_GxExtPlttState.bg_offset_bias = GX_EXTPLTT_G_OFFSET_BIAS;
        break;
    case GX_VRAM_BANK_F:
    case GX_VRAM_BANK_FG:
        g_GxExtPlttState.bg_vram_base = NNS3D_VRAM_LCDC_F_BASE;
        g_GxExtPlttState.bg_offset_bias = 0;
        break;
    }
}
