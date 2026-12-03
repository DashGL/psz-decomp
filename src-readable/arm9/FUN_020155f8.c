// FUN_020155f8 - readable. matched: src/arm9/FUN_020155f8.c
/* Dispatch a BG palette load to either extended palette VRAM or standard BG palette RAM. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGLoadPaletteToSlot(s32 bg_id, s32 is_ext_pltt, void *pltt_data, u32 load_mode)
{
    if (is_ext_pltt) {
        u32 slot = NNSi_G2dBGGetExtPlttSlot(NNS_V2_U32(bg_id));
        NNSi_G2dBGLoadExtPalette(NNS_V2_S32(slot), pltt_data, load_mode);
    } else
        NNSi_G2dBGLoadStdPalette(bg_id, pltt_data, load_mode);
}
