// FUN_02012e70 - readable. matched: src/arm9/FUN_02012e70.c
/* Append a batch of OAM attribute entries to the OAM manager's managed buffer if capacity permits. */
#include "psz_sdk_arm_v4.h"

#pragma opt_dead_assignments off

BOOL NNS_G2dSetOamManagerSprite(NnsV4G2dOamManager *mgr, const NnsV4G2dOamAttrFull *src_oams, u16 count)
{
    if (NNSi_V4G2dHasOamCapacity(&mgr->attr_area, count)) {
        s32 oam_idx;
        NnsV4G2dOamAttrFull *dst_oams = &NNSi_V4G2dGetOamBuf(mgr->oam_type)[mgr->attr_area.cur_idx];
        for (oam_idx = 0; oam_idx < count; oam_idx++) {
            dst_oams[oam_idx].attr0 = src_oams->attr0;
            dst_oams[oam_idx].attr1 = src_oams->attr1;
            dst_oams[oam_idx].attr2 = src_oams->attr2;
            src_oams++;
            mgr->attr_area.cur_idx++;
        }
        return 1;
    }
    return 0;
}
