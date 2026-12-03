// FUN_02014b1c - readable. matched: src/arm9/FUN_02014b1c.c
/* Return the 2D matrix cache slot pointer for the specified cache index. */
#include <psz_sdk_arm_v2.h>

NnsV2G2dMtxCache *NNSi_G2dGetMtxCacheByIdx(u32 cache_idx)
{
    return NNS_V2_MTX_CACHE_AT(cache_idx);
}
