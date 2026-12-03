// FUN_02014374 - readable. matched: src/arm9/FUN_02014374.c
/* Begin a 2D renderer pass: clear cached affine slots and OAM buffer, push identity GE matrix, reset cache. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dBeginRenderingEx(s32 renderer)
{
    s32 slot_idx = 0;

    g_NnsV4G2dRndState.cur_renderer = renderer;
    g_NnsV4G2dRndState.cur_surface = 0;
    SDK_V4_VOL_U16(g_NnsV4G2dMtxCacheTag) = NNS_V4_G2D_RND_CACHE_INVALID;
    if (SDK_V4_S32(SDK_V4_VOL_U16(g_NnsV4G2dRndState.cur_mtx_idx)) > 0) {
        NnsV4G2dMtxCacheEntry *entry_ptr = g_NnsV4G2dMtxCacheBuf;
        do {
            NNS_V4_MI_FILL_FAST(-1, entry_ptr->affine_data, NNS_V4_G2D_MTX_AFFINE_SIZE);
            slot_idx++;
            entry_ptr++;
        } while (slot_idx < SDK_V4_S32(SDK_V4_VOL_U16(g_NnsV4G2dRndState.cur_mtx_idx)));
    }
    SDK_V4_VOL_U16(g_NnsV4G2dRndState.cur_mtx_idx) = 0;
    g_NnsV4G2dRndState.cur_flip_flags = 0;
    NNS_V4_MI_FILL_FAST(0, g_NnsV4G2dOamWorkBuf, NNS_V4_G2D_OAM_BUF_SIZE);
    G3_REG_MTX_PUSH = 0;
    G3_REG_MTX_IDENTITY = 0;
    NNS_V4_G2dRndResetMtxCache();
}
