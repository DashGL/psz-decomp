// FUN_0201347c - readable. matched: src/arm9/FUN_0201347c.c
/* Initialize all three VRAM base addresses inside a 2D palette proxy to invalid. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dInitPaletteVramLocation(NnsV2G2dPaletteProxy *pltt_proxy)
{
    s32 vram_idx;

    for (vram_idx = 0; vram_idx < NNS_G2D_VRAM_TYPE_MAX; vram_idx++)
        pltt_proxy->vram_loc.base_addr[vram_idx] = NNS_G2D_VRAM_ADDR_NONE;
}
