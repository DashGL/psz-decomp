// FUN_020154bc - readable. matched: src/arm9/FUN_020154bc.c
/* Configure an affine-extended 256x16 BG layer's graphics mode and hardware BGxCNT register. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGSetupAffineExtEx(s32 bg_id, s32 size_code, s32 area_over, s32 scr_base, s32 char_base)
{
    u16 *bgcnt_reg;

    if (bg_id <= NNS_G2D_BG_MAIN_MAX)
        NNSi_G2dBGChangeMainGraphicsMode(g_NnsG2dBGModeTableExt + (bg_id - 2) * 8);
    else
        NNSi_G2dBGChangeSubGraphicsMode(g_NnsG2dBGModeTableExt + (bg_id - 6) * 8);
    bgcnt_reg = g_NnsG2dBGCntRegs[bg_id];
    *bgcnt_reg = (*bgcnt_reg & NNS_G2D_BG_CNT_PRESERVE_MASK) |
                 NNS_V2_U16((size_code << 14) | (scr_base << 8) | (char_base << 2) | (area_over << 13));
}
