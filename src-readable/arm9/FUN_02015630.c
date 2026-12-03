// FUN_02015630 - readable. matched: src/arm9/FUN_02015630.c
/* Select extended vs standard BG palette target from screen/palette format and DISPCNT state. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGLoadPalette(s32 bg_id, NnsV2G2dPaletteData *pltt_data, NnsV2G2dScreenData *scn_data, u32 load_mode)
{
    u16 scr_fmt = scn_data->screen_format;

    if (!scr_fmt && scn_data->color_mode == 1) {
        s32 use_ext;
        if (bg_id <= NNS_G2D_BG_MAIN_MAX)
            use_ext = NNS_V2_IS_EXT_PLTT_MAIN();
        else
            use_ext = NNS_V2_IS_EXT_PLTT_SUB();
        NNSi_G2dBGLoadPaletteToSlot(bg_id, use_ext, pltt_data, load_mode);
    } else
        NNSi_G2dBGLoadPaletteToSlot(bg_id, pltt_data->fmt != NNS_G2D_BG_PLTT_4BPP && scr_fmt != 1, pltt_data, load_mode);
}
