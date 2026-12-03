// FUN_0201da60 - readable. matched: src/arm9/FUN_0201da60.c
/* Locate the active SBC node's scale payload in the model node table and invoke the joint SRT callback. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dSbcNodeDescCallback(u8 *out_result)
{
    NnsV4G3dRS *rs = g_NnsV4G3dCurRS;
    u8 *cmd = rs->cmd_ptr;
    u32 node_idx = cmd[1];
    u8 *node_payload = NNSi_V4G3dGetDictTargetByIdx(rs->node_data, node_idx);
    u16 srt_flag = *SDK_V4_U16_PTR(node_payload);

    node_payload += 4;
    if (!(srt_flag & NNS_V4_G3D_SRT_FLAG_TRANS_ZERO))
        node_payload += 12;
    if (!(srt_flag & NNS_V4_G3D_SRT_FLAG_ROT_ZERO)) {
        if (srt_flag & NNS_V4_G3D_SRT_FLAG_PIVOT_EXIST)
            node_payload += 4;
        else
            node_payload += 16;
    }
    rs->func_jnt_srt(out_result, node_payload, cmd, srt_flag);
}
