// FUN_0201a974 - readable. matched: src/arm9/FUN_0201a974.c
/* Execute the NNS_G3d SBC MAT command by resolving the material entry and dispatching by item tag. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dFuncSbc_MAT(NnsV4G3dRS *rs, s32 opt)
{
    u32 flags = rs->flags;

    if (!(flags & NNS_V4_G3D_RS_FLAG_OPT_SKIP_SBCDRAW)) {
        u32 mat_idx = rs->cmd_ptr[1];
        if ((flags & NNS_V4_G3D_RS_FLAG_NODE_VISIBLE) ||
            !(flags & NNS_V4_G3D_RS_FLAG_CURRENT_MAT_SET) ||
            mat_idx != rs->cur_mat_id) {
            u8 *mat_entry = NNSi_V4G3dGetMatByIdx(rs->mat_data, mat_idx);
            g_NnsV4G3dFuncSbcMatTable[*SDK_V4_U16_PTR(mat_entry)](rs, opt, mat_entry, mat_idx);
        }
    }
    rs->cmd_ptr += 2;
}
