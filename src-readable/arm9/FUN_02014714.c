// FUN_02014714 - readable. matched: src/arm9/FUN_02014714.c
/* Pop one level from the NitroSystem 2D renderer matrix stack and update the cache dirty threshold. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dPopMtx(void)
{
    if (NNS_V2_IS_LE_ZERO(g_NnsG2dRndState.mtx_stack_pos))
        return;
    {
        s32 next_pos = g_NnsG2dRndState.mtx_stack_pos - 1;
        u16 prev_dirty = NNS_V2_VOL_U16(g_NnsG2dMtxCacheDirtyLevel);
        g_NnsG2dRndState.mtx_stack_pos = next_pos;
        if (prev_dirty > next_pos)
            g_NnsG2dMtxCacheDirtyLevel = NNS_G2D_MTX_CACHE_INVALID_LEVEL;
    }
}
