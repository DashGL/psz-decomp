// FUN_020148c4 - readable. matched: src/arm9/FUN_020148c4.c
/* Concatenate a 2D Z-rotation (sin, cos) onto the top of both 2D renderer matrix stacks and mark affine state. */
#include "psz_sdk_arm_v4.h"

#pragma opt_propagation off

void NNS_G2dRotZ(s32 sin_val, s32 cos_val)
{
    s32 rot_mtx[6];
    NnsV4G2dRndState *state = &g_NnsV4G2dRndState;
    s32 zero = 0;
    s32 stack_ofs = state->cur_surface * 24;

    rot_mtx[1] = sin_val;
    rot_mtx[0] = cos_val;
    rot_mtx[3] = cos_val;
    rot_mtx[2] = -sin_val;
    rot_mtx[4] = zero;
    rot_mtx[5] = zero;
    NNS_V4_G2dMtx23Concat(rot_mtx, SDK_V4_ADD_BYTES(g_NnsV4G2dMtxStack, stack_ofs),
                          SDK_V4_ADD_BYTES(g_NnsV4G2dMtxStack, stack_ofs));
    NNS_V4_G2dMtx23Concat(rot_mtx, &g_NnsV4G2dMtxStackAux[g_NnsV4G2dRndState.cur_surface],
                          &g_NnsV4G2dMtxStackAux[g_NnsV4G2dRndState.cur_surface]);
    if (!NNSi_V4G2dCheckMtxStackActive())
        g_NnsV4G2dMtxCacheTag = SDK_V4_U16(g_NnsV4G2dRndState.cur_surface);
    {
        NnsV4G2dMtxFlagEntry *entry = &g_NnsV4G2dOamWorkBuf[SDK_V4_U16(g_NnsV4G2dRndState.cur_surface)];
        switch (entry->state) {
        case 0:
        case 2:
        case 3:
            SDK_V4_VOL_U16(entry->affine_id) = NNSi_V4G2dAllocAffineIdx();
            entry->state = 1;
            break;
        case 1:
            break;
        }
    }
}
