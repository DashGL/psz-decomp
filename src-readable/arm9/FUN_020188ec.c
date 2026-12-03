// FUN_020188ec - readable. matched: src/arm9/FUN_020188ec.c
/* Decode the current screen dimensions in tiles for a hardware BG layer from BGCNT and DISPCNT. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGGetScreenSize(s32 *out_width, s32 *out_height, s32 bg_id)
{
    s32 shape_code = (NNS_V2_READ_BGCNT_VOL(bg_id) & NNS_G2D_BG_SHAPE_MASK) >> NNS_G2D_BG_SHAPE_SHIFT;
    s32 local_bg = bg_id & NNS_G2D_BG_MAIN_MAX;
    s32 disp_mode;

    if (bg_id <= NNS_G2D_BG_MAIN_MAX)
        disp_mode = NNS_V2_S32(REG_DISPCNT & NNS_G2D_BG_MODE_MASK);
    else
        disp_mode = NNS_V2_S32(REG_DB_DISPCNT & NNS_G2D_BG_MODE_MASK);
    if ((local_bg == 2 && (disp_mode == 2 || disp_mode >= 4)) || (local_bg == 3 && disp_mode >= 1)) {
        *out_width = 16 << shape_code;
        *out_height = 16 << shape_code;
    } else {
        *out_width = (shape_code & 1) ? 64 : 32;
        *out_height = (shape_code & 2) ? 64 : 32;
    }
}
