// FUN_0201aaf8 - readable. matched: src/arm9/FUN_0201aaf8.c
/* Execute the NNS_G3d SBC SHP command by resolving the shape entry and dispatching by item tag. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dFuncSbc_SHP(NnsV4G3dRS *rs, s32 opt)
{
    u32 flags = rs->flags;

    if (!(flags & NNS_V4_G3D_RS_FLAG_OPT_SKIP_SBCDRAW) &&
        (flags & NNS_V4_G3D_RS_FLAG_NODE_VISIBLE) &&
        !(flags & NNS_V4_G3D_RS_FLAG_OPT_NO_SHP)) {
        u32 shp_idx = rs->cmd_ptr[1];
        u8 *shp_entry = NNSi_V4G3dGetDictTargetByIdx(rs->shp_data, shp_idx);
        g_NnsV4G3dFuncSbcShpTable[*SDK_V4_U16_PTR(shp_entry)](rs, opt, shp_entry, shp_idx);
    }
    rs->cmd_ptr += 2;
}
