// FUN_02015bc0 - readable. matched: src/arm9/FUN_02015bc0.c
/* Load optional BG palette, character tile, and screen map data into VRAM for a BG layer. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGLoadResources(u32 bg_id, NnsV2G2dScreenData *scn_data, void *char_data, NnsV2G2dPaletteData *pltt_data, u32 char_ofs, u32 pltt_mode)
{
    if (pltt_data && scn_data)
        NNSi_G2dBGLoadPalette(NNS_V2_S32(bg_id), pltt_data, scn_data, pltt_mode);
    if (char_data)
        NNSi_G2dBGLoadCharData(bg_id, char_data, char_ofs);
    if (scn_data)
        NNSi_G2dBGLoadScreenData(bg_id, scn_data);
}
