// FUN_0201345c - readable. matched: src/arm9/FUN_0201345c.c
/* Return the stored VRAM address for a given VRAM target from an image location record. */
#include <psz_sdk_arm_v2.h>

s32 NNSi_G2dGetImageVramLocation(const NnsV2G2dVramLocation *vram_loc, s32 vram_type)
{
    return vram_loc->base_addr[vram_type];
}
