// FUN_02015834 - readable. matched: src/arm9/FUN_02015834.c
/* Dispatch BG control register setup by screen type (text, affine, or affine-extended). */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGSetupControl(u32 bg_id, u32 bg_type, s32 color_mode, u32 scr_width, u32 scr_height, u32 scr_base, u32 char_base)
{
    switch (bg_type) {
    case NNS_G2D_BG_TYPE_TEXT:
        NNSi_G2dBGSetupText(NNS_V2_S32(bg_id), color_mode, NNS_V2_S32(scr_width), NNS_V2_S32(scr_height), NNS_V2_S32(scr_base), NNS_V2_S32(char_base));
        break;
    case NNS_G2D_BG_TYPE_AFFINE:
        NNSi_G2dBGSetupAffine(NNS_V2_S32(bg_id), NNS_V2_S32(scr_width), NNS_V2_S32(scr_height), NNS_V2_S32(scr_base), NNS_V2_S32(char_base));
        break;
    case NNS_G2D_BG_TYPE_AFFINE_EXT:
        NNSi_G2dBGSetupAffineExt(NNS_V2_S32(bg_id), NNS_V2_S32(scr_width), NNS_V2_S32(scr_height), NNS_V2_S32(scr_base), NNS_V2_S32(char_base));
        break;
    }
}
