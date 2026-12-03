// FUN_0201a420 - readable. matched: src/arm9/FUN_0201a420.c
/* Execute the NNS_G3d SBC MTX command (restore matrix stack index) with optional A/C callbacks. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dFuncSbc_MTX(NnsV4G3dRS *rs)
{
    if (!(rs->flags & NNS_V4_G3D_RS_FLAG_OPT_SKIP_SBCDRAW) &&
        (rs->flags & NNS_V4_G3D_RS_FLAG_NODE_VISIBLE)) {
        s32 timing = rs->cb_mtx ? rs->cb_mtx_timing : 0;
        u32 skip_flag;

        if (timing == NNS_V4_G3D_SBC_TIMING_A) {
            rs->flags &= ~NNS_V4_G3D_RS_FLAG_SKIP;
            rs->cb_mtx(rs);
            timing = rs->cb_mtx ? rs->cb_mtx_timing : 0;
            skip_flag = rs->flags & NNS_V4_G3D_RS_FLAG_SKIP;
        } else
            skip_flag = 0;
        if (!skip_flag) {
            u32 mtx_idx = rs->cmd_ptr[1];
            if (!(rs->flags & NNS_V4_G3D_RS_FLAG_OPT_NOGECMD))
                NNS_V4_G3dGeBufferOP_N(NNS_V4_G3D_GLB_OP_MTX_RESTORE, &mtx_idx, 1);
        }
        if (timing == NNS_V4_G3D_SBC_TIMING_C) {
            rs->flags &= ~NNS_V4_G3D_RS_FLAG_SKIP;
            rs->cb_mtx(rs);
        }
    }
    rs->cmd_ptr += 2;
}
