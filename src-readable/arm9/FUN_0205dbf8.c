// FUN_0205dbf8 - readable. matched: src/arm9/FUN_0205dbf8.c
/* Assign VRAM bank H to Sub-BG extended palette and update REG_DB_DISPCNT enable bit. */
#include <psz_nns_g3d.h>

void GX_SetBankForSubBGExtPltt(u16 bank_mask)
{
    g_GxVramBankState.lcdc_mask = (g_GxVramBankState.lcdc_mask | g_GxVramBankState.sub_bg_ext_pltt_mask) & ~bank_mask;
    g_GxVramBankState.sub_bg_ext_pltt_mask = bank_mask;
    if (bank_mask) {
        if (bank_mask == GX_VRAM_BANK_H) {
            NNS3D_REG_DISPCNT_SUB |= GX_DISPCNT_BG_EXTPLTT_BIT;
            NNS3D_REG_VRAMCNT_H = GX_VRAMCNT_SUB_BG_EXTPLTT_H;
        }
    } else
        NNS3D_REG_DISPCNT_SUB &= ~GX_DISPCNT_BG_EXTPLTT_BIT;
    GXi_EnableBanksForLCDC(g_GxVramBankState.lcdc_mask);
}
