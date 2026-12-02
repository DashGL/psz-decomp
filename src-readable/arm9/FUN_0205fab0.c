// FUN_0205fab0 - readable. matched: src/arm9/FUN_0205fab0.c
/* Switch clear-image VRAM banks to LCDC and record the base address for color/depth loads. */
#include <psz_nns_g3d.h>

void GX_BeginLoadClearImage(void)
{
    u32 bank_mask = GX_DisableBankForClearImage();

    g_GxTexLoadState.clear_img_bank = bank_mask;
    switch (bank_mask) {
    case GX_VRAM_BANK_B:
    case GX_VRAM_BANK_AB:
        g_GxTexLoadState.clear_img_base = NNS3D_VRAM_LCDC_CLRIMG_B;
        break;
    case GX_VRAM_BANK_D:
    case GX_VRAM_BANK_CD:
        g_GxTexLoadState.clear_img_base = NNS3D_VRAM_LCDC_CLRIMG_D;
        break;
    case GX_VRAM_BANK_A:
        g_GxTexLoadState.clear_img_base = NNS3D_VRAM_LCDC_CLRIMG_A;
        break;
    case GX_VRAM_BANK_C:
        g_GxTexLoadState.clear_img_base = NNS3D_VRAM_LCDC_CLRIMG_C;
        break;
    }
}
