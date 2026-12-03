// FUN_02015c1c - readable. matched: src/arm9/FUN_02015c1c.c
/* Configure a BG layer's control register from screen metadata and load its VRAM resources. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dBGSetupEx(u32 bg_id, NnsV2G2dScreenData *scn_data, void *char_data, NnsV2G2dPaletteData *pltt_data, u32 char_ofs, u32 pltt_mode, u32 scr_base, u32 char_base)
{
    NNSi_G2dBGSetupControl(
        bg_id, scn_data->screen_format, NNS_V2_BOOL_NZ(scn_data->color_mode),
        scn_data->screen_width, scn_data->screen_height, scr_base, char_base);
    NNSi_G2dBGLoadResources(bg_id, scn_data, char_data, pltt_data, char_ofs, pltt_mode);
}
