// FUN_02012cf4 - readable. matched: src/arm9/FUN_02012cf4.c
/* Claim an attribute and optional affine range in the global OAM manager table and initialize the manager. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G2dGetNewOamManagerInstance(NnsV4G2dOamManager *mgr, u16 attr_from, u16 attr_cnt,
                                    u16 affine_from, u16 affine_cnt, s32 oam_type)
{
    NnsV4G2dOamInstanceBuf *inst = &g_NnsV4G2dOamAffine0[oam_type];
    u16 attr_end = attr_from + (attr_cnt - 1);
    u16 *affine_owners;

    if (NNSi_V4G2dCheckOamRangeFree(inst->attr_owner, attr_from, attr_end)) {
        mgr->owner_id = g_NnsV4G2dOamOwnerCounter++;
        mgr->attr_area.from_idx = attr_from;
        mgr->attr_area.to_idx = attr_end;
        mgr->attr_area.cur_idx = attr_from;
        NNS_V4_MI_FILL16(mgr->owner_id, SDK_V4_ADD_BYTES(inst->attr_owner, attr_from << 1), (attr_end - attr_from + 1) << 1);
    } else
        return 0;
    affine_owners = inst->affine_owner;
    if (!affine_cnt) {
        mgr->affine_area.from_idx = NNS_V4_G2D_AFFINE_SLOT_MAX;
        mgr->affine_area.to_idx = 0;
        mgr->affine_area.cur_idx = mgr->affine_area.from_idx;
    } else {
        u16 affine_end = affine_from + (affine_cnt - 1);
        if (NNSi_V4G2dCheckOamRangeFree(affine_owners, affine_from, affine_end)) {
            mgr->affine_area.from_idx = affine_from;
            mgr->affine_area.to_idx = affine_end;
            mgr->affine_area.cur_idx = affine_from;
            NNS_V4_MI_FILL16(mgr->owner_id, SDK_V4_ADD_BYTES(affine_owners, affine_from << 1), (affine_end - affine_from + 1) << 1);
        } else
            return 0;
    }
    mgr->use_fast_transfer = 0;
    mgr->oam_type = oam_type;
    return 1;
}
