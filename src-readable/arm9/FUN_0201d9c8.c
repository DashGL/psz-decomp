// FUN_0201d9c8 - readable. matched: src/arm9/FUN_0201d9c8.c
/* Load the default joint translation vector (or zero-translation flag) for the active SBC node. */
#include <psz_sdk_arm_v3.h>

void NNSi_G3dGetJointS(NnsV3G3dJntAnmResult *out)
{
    NnsV3G3dRS *rs = g_NnsG3dCurRS;
    u32 node_idx = NNS_V3_G3D_RS_NODE_IDX(rs);
    NnsV3G3dNodeData *node = NNS_V3_G3D_NODE_DATA(NNS_V3_G3dGetNodeDataByIdx(rs->node_info_dict, node_idx));

    if (node->flag & 1)
        out->flag |= NNS_V3_G3D_JNT_FLAG_TRANS_ZERO;
    else {
        out->trans.x = node->trans.x;
        out->trans.y = node->trans.y;
        out->trans.z = node->trans.z;
    }
}
