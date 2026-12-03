// FUN_020137f4 - readable. matched: src/arm9/FUN_020137f4.c
/* Reset all three cached OAM affine parameter indices in a 2D matrix cache slot to invalid. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dResetMtxCacheAffineIdx(NnsV2G2dMtxCache *mtx_cache)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < NNS_G2D_VRAM_TYPE_MAX; slot_idx++)
        mtx_cache->affine_idx[slot_idx] = NNS_G2D_VRAM_ADDR_NONE;
}
