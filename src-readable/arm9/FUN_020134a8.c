// FUN_020134a8 - readable. matched: src/arm9/FUN_020134a8.c
/* Return the stored palette VRAM address for a given VRAM target from a palette proxy. */
#include <psz_sdk_arm_v2.h>

s32 NNSi_G2dGetPaletteVramLocation(const NnsV2G2dPaletteProxy *pltt_proxy, s32 vram_type)
{
    return pltt_proxy->vram_loc.base_addr[vram_type];
}
