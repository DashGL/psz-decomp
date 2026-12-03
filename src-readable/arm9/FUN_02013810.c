// FUN_02013810 - readable. matched: src/arm9/FUN_02013810.c
/* Reset the top matrix on the NitroSystem 2D renderer stack to identity and clear its Z depth. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dLoadIdentity(void)
{
    u32 stack_pos = NNS_V2_U32(g_NnsG2dRndState.mtx_stack_pos);

    if (g_NnsG2dRndState.flag_2d_only) {
        g_NnsG2dMtxStack2D[stack_pos].m[4] = 0;
        g_NnsG2dMtxStack2D[stack_pos].m[5] = 0;
    } else {
        NnsV2G2dMtx23 *top_mtx = &g_NnsG2dMtxStack2D[stack_pos];
        top_mtx->m[0] = FX32_ONE;
        top_mtx->m[1] = 0;
        top_mtx->m[2] = 0;
        top_mtx->m[3] = FX32_ONE;
        top_mtx->m[4] = 0;
        top_mtx->m[5] = 0;
        g_NnsG2dMtxStack3D[stack_pos] = *top_mtx;
    }
    g_NnsG2dMtxZStack[stack_pos] = 0;
}
