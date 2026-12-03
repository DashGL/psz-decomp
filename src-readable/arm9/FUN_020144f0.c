// FUN_020144f0 - readable. matched: src/arm9/FUN_020144f0.c
/* Push the 2D renderer matrix stack and duplicate/advance the top affine cache state entry. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dPushMtx(void)
{
    NnsV4G2dRndTargetOwner *rnd = SDK_V4_PTR(g_NnsV4G2dRndState.cur_renderer);

    if (!(rnd->opt_flags & 1)) {
        u16 prev_idx = SDK_V4_U16(g_NnsV4G2dRndState.cur_surface);
        NNSi_V4G2dPushMtxStack();
        {
            u16 next_idx = SDK_V4_U16(g_NnsV4G2dRndState.cur_surface);
            g_NnsV4G2dOamWorkBuf[next_idx] = g_NnsV4G2dOamWorkBuf[prev_idx];
            if (g_NnsV4G2dOamWorkBuf[prev_idx].state == 1)
                g_NnsV4G2dOamWorkBuf[next_idx].state = 2;
            else
                g_NnsV4G2dOamWorkBuf[next_idx].state = g_NnsV4G2dOamWorkBuf[prev_idx].state;
        }
    } else
        NNSi_V4G2dPushMtxStack();
}
