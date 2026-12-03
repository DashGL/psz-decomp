// FUN_020153ac - readable. matched: src/arm9/FUN_020153ac.c
/* Configure a text BG layer's graphics mode and hardware BGxCNT register fields. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGSetupTextEx(s32 bg_id, s32 size_code, s32 color_mode, s32 scr_base, s32 char_base)
{
    s32 ext_slot = 0;
    s32 local_bg = bg_id & NNS_G2D_BG_MAIN_MAX;
    u16 *bgcnt_reg;

    if (bg_id <= NNS_G2D_BG_MAIN_MAX) {
        s32 pltt_bank = GX_GetBankForBGExtPltt();
        if (pltt_bank != 0x20 && pltt_bank != 0x10 && pltt_bank != 0x60)
            ext_slot = 1;
        NNSi_G2dBGChangeMainGraphicsMode(g_NnsG2dBGModeTableText + (local_bg << 3));
    } else
        NNSi_G2dBGChangeSubGraphicsMode(g_NnsG2dBGModeTableText + (local_bg << 3));
    bgcnt_reg = g_NnsG2dBGCntRegs[bg_id];
    *bgcnt_reg = (*bgcnt_reg & NNS_G2D_BG_CNT_PRESERVE_MASK) |
                 NNS_V2_U16((size_code << 14) | (scr_base << 8) | (char_base << 2) | (ext_slot << 13) | (color_mode << 7));
}
