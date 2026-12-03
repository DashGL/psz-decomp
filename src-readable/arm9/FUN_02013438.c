// FUN_02013438 - readable. matched: src/arm9/FUN_02013438.c
/* Initialize all three VRAM base addresses in a 2D image location record to invalid. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dInitImageVramLocation(NnsV2G2dVramLocation *vram_loc)
{
    s32 vram_idx;

    for (vram_idx = 0; vram_idx < NNS_G2D_VRAM_TYPE_MAX; vram_idx++)
        vram_loc->base_addr[vram_idx] = NNS_G2D_VRAM_ADDR_NONE;
}
