// FUN_020132ec - readable. matched: src/arm9/FUN_020132ec.c
/* Reset an OAM manager's managed attribute buffer to hidden (Y=192) and rewind attribute/affine cursors. */
#include "psz_sdk_arm_v4.h"

#pragma opt_dead_assignments off

void NNS_G2dResetOamManagerBuffer(NnsV4G2dOamManager *mgr)
{
    if (mgr->use_fast_transfer) {
        s32 area_ok = (mgr->attr_area.cur_idx <= mgr->attr_area.to_idx + 1 &&
                       mgr->attr_area.from_idx <= mgr->attr_area.to_idx);
        u32 byte_size = area_ok
            ? (SDK_V4_U32(SDK_V4_U16(mgr->attr_area.to_idx - mgr->attr_area.from_idx + 1)) << 3)
            : 0;
        NnsV4G2dOamAttrFull *oam_base = g_NnsV4G2dOamAffine0[mgr->oam_type].oam;
        void *clear_dst = &oam_base[mgr->attr_area.from_idx];

        NITRO_V4_DcFlushRangeAlt(clear_dst, byte_size);
        if (SDK_V4_S32(g_NnsV4G2dBgDmaNo) != -1)
            NITRO_V4_MiDmaFill32(SDK_V4_S32(g_NnsV4G2dBgDmaNo), clear_dst, NNS_V4_G2D_OAM_HIDDEN_Y, byte_size);
        else
            NNS_V4_MI_FILL32(NNS_V4_G2D_OAM_HIDDEN_Y, SDK_V4_U32(clear_dst), byte_size);
    } else {
        u32 oam_type = mgr->oam_type;
        u16 start_idx = mgr->attr_area.from_idx;
        NnsV4G2dOamAttrFull *oam_ptr = &g_NnsV4G2dOamAffine0[oam_type].oam[start_idx];
        u16 entry_cnt = SDK_V4_U16(mgr->attr_area.to_idx - start_idx + 1);
        u16 oam_idx;

        for (oam_idx = 0; oam_idx < entry_cnt; oam_idx++) {
            oam_ptr->attr0 = NNS_V4_G2D_OAM_HIDDEN_Y;
            oam_ptr++;
        }
    }
    mgr->attr_area.cur_idx = mgr->attr_area.from_idx;
    mgr->affine_area.cur_idx = mgr->affine_area.from_idx;
}
