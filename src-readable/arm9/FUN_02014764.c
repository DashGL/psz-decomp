// FUN_02014764 - readable. matched: src/arm9/FUN_02014764.c
/* Translate the top matrix of the NitroSystem 2D renderer matrix stack by (x, y, z). */
#include <psz_sdk_arm_v3.h>

#pragma opt_propagation off

void NNS_G2dTranslate(fx32 x, fx32 y, fx32 z)
{
    if (g_NnsG2dRndState.is_2d_only) {
        s32 stack_idx = g_NnsG2dRndState.mtx_stack_idx;
        g_NnsG2dRndMtxStack2D[stack_idx].m[4] += x;
        g_NnsG2dRndMtxStack2D[stack_idx].m[5] += y;
        g_NnsG2dRndZStack[stack_idx] += z;
    } else {
        NnsV3G2dMtx23 trans;
        trans.m[4] = x;
        trans.m[0] = FX32_ONE;
        trans.m[1] = 0;
        trans.m[2] = 0;
        trans.m[3] = FX32_ONE;
        trans.m[5] = y;
        NNSi_G2dMtx23Mul(&trans, &g_NnsG2dRndMtxStack2D[g_NnsG2dRndState.mtx_stack_idx], &g_NnsG2dRndMtxStack2D[g_NnsG2dRndState.mtx_stack_idx]);
        NNSi_G2dMtx23Mul(&trans, &g_NnsG2dRndMtxStack3D[g_NnsG2dRndState.mtx_stack_idx], &g_NnsG2dRndMtxStack3D[g_NnsG2dRndState.mtx_stack_idx]);
        g_NnsG2dRndZStack[g_NnsG2dRndState.mtx_stack_idx] += z;
    }
}
