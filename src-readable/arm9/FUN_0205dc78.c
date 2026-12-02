// FUN_0205dc78 - readable. matched: src/arm9/FUN_0205dc78.c
/* Assign VRAM bank I to Sub-OBJ extended palette and update REG_DB_DISPCNT enable bit. */
#include <psz_nns_g3d.h>

void GX_SetBankForSubOBJExtPltt(u16 bank_mask)
{
    g_GxVramBankState.lcdc_mask = (g_GxVramBankState.lcdc_mask | g_GxVramBankState.sub_obj_ext_pltt_mask) & ~bank_mask;
    g_GxVramBankState.sub_obj_ext_pltt_mask = bank_mask;
    if (bank_mask) {
        if (bank_mask == GX_VRAM_BANK_I) {
            NNS3D_REG_DISPCNT_SUB |= GX_DISPCNT_OBJ_EXTPLTT_BIT;
            NNS3D_REG_VRAMCNT_I = GX_VRAMCNT_SUB_OBJ_EXTPLTT_I;
        }
    } else
        NNS3D_REG_DISPCNT_SUB &= ~GX_DISPCNT_OBJ_EXTPLTT_BIT;
    GXi_EnableBanksForLCDC(g_GxVramBankState.lcdc_mask);
}
