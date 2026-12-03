// FUN_0201a2a4 - readable. matched: src/arm9/FUN_0201a2a4.c
/* Execute the NNS_G3d SBC NODE command: evaluate node visibility with optional timing A/B/C callbacks. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dFuncSbc_NODE(NnsV4G3dRS *rs)
{
    if (!(rs->flags & NNS_V4_G3D_RS_FLAG_OPT_SKIP_SBCDRAW)) {
        u8 node_id = rs->cmd_ptr[1];
        u32 timing;
        u32 skip_flag;

        rs->cur_node_id = node_id;
        rs->flags |= NNS_V4_G3D_RS_FLAG_CUR_NODE_SET;
        rs->vis_res_ptr = &rs->vis_res_buf;
        timing = rs->cb_node ? rs->cb_node_timing : 0;
        if (timing == NNS_V4_G3D_SBC_TIMING_A) {
            rs->flags &= ~NNS_V4_G3D_RS_FLAG_SKIP;
            rs->cb_node(rs);
            timing = rs->cb_node ? rs->cb_node_timing : 0;
            skip_flag = rs->flags & NNS_V4_G3D_RS_FLAG_SKIP;
        } else
            skip_flag = 0;
        if (!skip_flag) {
            NnsV4G3dRenderObjVis *robj = rs->render_obj;
            if (!robj->anm_vis ||
                !(robj->rec_jnt_anm_bits[SDK_V4_U32(node_id) >> 5] & (1 << (node_id & 0x1f))) ||
                !robj->func_blend_vis(rs->vis_res_ptr, robj->anm_vis, node_id))
                *rs->vis_res_ptr = rs->cmd_ptr[2] & 1;
        }
        if (timing == NNS_V4_G3D_SBC_TIMING_B) {
            rs->flags &= ~NNS_V4_G3D_RS_FLAG_SKIP;
            rs->cb_node(rs);
            timing = rs->cb_node ? rs->cb_node_timing : 0;
            skip_flag = rs->flags & NNS_V4_G3D_RS_FLAG_SKIP;
        } else
            skip_flag = 0;
        if (!skip_flag) {
            if (*rs->vis_res_ptr)
                rs->flags |= NNS_V4_G3D_RS_FLAG_NODE_VISIBLE;
            else
                rs->flags &= ~NNS_V4_G3D_RS_FLAG_NODE_VISIBLE;
        }
        if (timing == NNS_V4_G3D_SBC_TIMING_C) {
            rs->flags &= ~NNS_V4_G3D_RS_FLAG_SKIP;
            rs->cb_node(rs);
        }
    }
    rs->cmd_ptr += 3;
}
