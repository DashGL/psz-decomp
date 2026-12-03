// FUN_0201aa24 - readable. matched: src/arm9/FUN_0201aa24.c
/* Send an NNS_G3d shape display list to the GE FIFO with SBC timing A, B, and C callbacks. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dSendShpDL(NnsV4G3dRS *rs, s32 opt, NnsV4G3dShpData *shp)
{
    s32 timing = rs->cb_shp ? rs->cb_shp_timing : 0;
    s32 skip_flag;

    if (timing == NNS_V4_G3D_SBC_TIMING_A) {
        rs->flags &= ~NNS_V4_G3D_RS_FLAG_SKIP;
        rs->cb_shp(rs);
        timing = rs->cb_shp ? rs->cb_shp_timing : 0;
        skip_flag = rs->flags & NNS_V4_G3D_RS_FLAG_SKIP;
    } else
        skip_flag = 0;
    if (!skip_flag && !(rs->flags & NNS_V4_G3D_RS_FLAG_OPT_NOGECMD))
        NNS_V4_G3dGeSendDL(SDK_V4_ADD_BYTES(shp, shp->ofs_dl), shp->size_dl);
    if (timing == NNS_V4_G3D_SBC_TIMING_B) {
        rs->flags &= ~NNS_V4_G3D_RS_FLAG_SKIP;
        rs->cb_shp(rs);
        timing = rs->cb_shp ? rs->cb_shp_timing : 0;
    }
    if (timing == NNS_V4_G3D_SBC_TIMING_C) {
        rs->flags &= ~NNS_V4_G3D_RS_FLAG_SKIP;
        rs->cb_shp(rs);
    }
}
