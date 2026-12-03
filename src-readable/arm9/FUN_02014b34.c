// FUN_02014b34 - readable. matched: src/arm9/FUN_02014b34.c
/* Initialize the 2D matrix cache pool and clear every 48-byte matrix cache entry. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dInitMtxCacheModule(NnsV2G2dMtxCache *cache_array, u32 cache_count, u32 cache_mode)
{
    u32 entry_idx = 0;

    NNS_V2_SET_MTX_CACHE_MGR(&g_NnsG2dMtxCacheMgr, cache_mode, cache_count, cache_array);
    if (!cache_count)
        return;
    do {
        NNSi_G2dResetMtxCacheAffineIdx(cache_array);
        cache_array->mtx_words[0] = 0;
        cache_array->mtx_words[1] = 0;
        cache_array->mtx_words[2] = 0;
        cache_array->mtx_words[3] = 0;
        cache_array->mtx_words[4] = 0;
        cache_array->mtx_words[5] = 0;
        cache_array->mtx_words[6] = 0;
        cache_array->mtx_words[7] = 0;
        cache_array->mtx_words[8] = 0;
        entry_idx++;
        cache_array++;
    } while (entry_idx < cache_count);
}
