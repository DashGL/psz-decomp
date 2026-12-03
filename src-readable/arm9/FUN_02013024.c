// FUN_02013024 - readable. matched: src/arm9/FUN_02013024.c
/* Append a 2x2 affine transform matrix to an OAM manager's affine buffer and return its slot index. */
#include "psz_sdk_arm_v4.h"

#pragma opt_dead_assignments off

u16 NNS_G2dEntryOamManagerAffine(NnsV4G2dOamManager *mgr, const NnsV4G2dMtxFx22 *mtx)
{
    if (NNSi_V4G2dHasOamCapacity(&mgr->affine_area, 1)) {
        u16 slot_idx = mgr->affine_area.cur_idx;
        NnsV4G2dOamAffineSlot *dst = &NNSi_V4G2dGetOamAffineBuf(SDK_V4_S32(mgr->oam_type))[slot_idx];
        dst->pa = SDK_V4_U16(mtx->_00 >> 4);
        dst->pb = SDK_V4_U16(mtx->_01 >> 4);
        dst->pc = SDK_V4_U16(mtx->_10 >> 4);
        dst->pd = SDK_V4_U16(mtx->_11 >> 4);
        mgr->affine_area.cur_idx++;
        return slot_idx;
    }
    return NNS_V4_G2D_OAM_AFFINE_NONE;
}
