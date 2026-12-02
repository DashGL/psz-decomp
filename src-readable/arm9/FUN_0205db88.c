// FUN_0205db88 - readable. matched: src/arm9/FUN_0205db88.c
/* Assign VRAM bank D or I to Sub-OBJ memory and return previously assigned banks to LCDC. */
#include <psz_nns_g3d.h>

void GX_SetBankForSubOBJ(s32 bank_mask)
{
    g_GxVramBankState.lcdc_mask = (g_GxVramBankState.lcdc_mask | g_GxVramBankState.sub_obj_mask) & ~bank_mask;
    g_GxVramBankState.sub_obj_mask = bank_mask;
    switch (bank_mask) {
    case GX_VRAM_BANK_D:
        NNS3D_REG_VRAMCNT_D = GX_VRAMCNT_SUB_OBJ_D;
        break;
    case GX_VRAM_BANK_I:
        NNS3D_REG_VRAMCNT_I = GX_VRAMCNT_SUB_OBJ_I;
        break;
    case 0:
        break;
    }
    GXi_EnableBanksForLCDC(g_GxVramBankState.lcdc_mask);
}
