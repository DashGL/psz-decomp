// FUN_0205f574 - readable. matched: src/arm9/FUN_0205f574.c
/* Switch main OBJ extended palette VRAM banks to LCDC and record the base address. */
#include <psz_nns_g3d.h>

void GX_BeginLoadOBJExtPltt(void)
{
    u32 bank_mask = GX_DisableBankForOBJExtPltt();

    g_GxExtPlttState.obj_bank = bank_mask;
    if (bank_mask == 0)
        return;
    switch (bank_mask) {
    case GX_VRAM_BANK_F:
        g_GxExtPlttState.obj_vram_base = NNS3D_VRAM_LCDC_F_BASE;
        break;
    case GX_VRAM_BANK_G:
        g_GxExtPlttState.obj_vram_base = NNS3D_VRAM_LCDC_G_BASE;
        break;
    }
}
