// FUN_02012f40 - readable. matched: src/arm9/FUN_02012f40.c
/* Append one OAM entry to the OAM manager buffer and optionally override its affine parameter index. */
#include "psz_sdk_arm_v4.h"

#pragma opt_dead_assignments off

BOOL NNS_G2dEntryOamManagerOamWithAffine(NnsV4G2dOamManager *mgr, const NnsV4G2dOamAttrFull *src_oam, u16 affine_idx)
{
    if (NNSi_V4G2dHasOamCapacity(&mgr->attr_area, 1)) {
        u32 oam_type = mgr->oam_type;
        NnsV4G2dOamAttrFull *dst_oam = &g_NnsV4G2dOamAffine0[oam_type].oam[mgr->attr_area.cur_idx];
        dst_oam->attr0 = src_oam->attr0;
        dst_oam->attr1 = src_oam->attr1;
        dst_oam->attr2 = src_oam->attr2;
        if (affine_idx != NNS_V4_G2D_OAM_AFFINE_NONE && (dst_oam->rs_mode & 1))
            dst_oam->rs_param = affine_idx;
        mgr->attr_area.cur_idx++;
        return 1;
    }
    return 0;
}
