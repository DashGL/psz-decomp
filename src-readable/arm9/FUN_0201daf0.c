// FUN_0201daf0 - readable. matched: src/arm9/FUN_0201daf0.c
/* Decode the current NNS_G3d joint's packed 3x3 or pivot rotation matrix into the animation result buffer. */
#include "psz_arm_tail_v1.h"
#pragma opt_common_subs off

void NNSi_G3dGetJointRotMtx(At1G3dJntAnmResult *out)
{
    u8 *rs_raw = g_G3dCurrentRS;
    u32 node_idx = AT1_G3D_RS_CUR_NODE_IDX(rs_raw);
    At1G3dResNodeData *jnt = At1_G3dGetJointData(AT1_G3D_RS_NODE_INFO(rs_raw), node_idx);
    u16 flags = jnt->flag;
    s16 *payload = AT1_G3D_JNT_PAYLOAD(jnt);

    if ((flags & 1) == 0)
        payload = AT1_G3D_SKIP_TRANS(payload);
    if ((flags & 2) == 0) {
        if (flags & 8) {
            int pivot_idx = AT1_INT(flags & 0xf0) >> 4;
            int elem_a = payload[0];
            int elem_b = payload[1];
            MI_Zero36B(out->rot);
            out->rot[pivot_idx] = (jnt->flag & 0x100) ? -0x1000 : 0x1000;
            out->rot[g_G3dPivotTable[pivot_idx].idx_a] = elem_a;
            out->rot[g_G3dPivotTable[pivot_idx].idx_b] = elem_b;
            out->rot[g_G3dPivotTable[pivot_idx].idx_c] = (jnt->flag & 0x200) ? -elem_b : elem_b;
            out->rot[g_G3dPivotTable[pivot_idx].idx_d] = (jnt->flag & 0x400) ? -elem_a : elem_a;
        } else {
            out->rot[0] = jnt->m00;
            out->rot[1] = payload[0];
            out->rot[2] = payload[1];
            out->rot[3] = payload[2];
            out->rot[4] = payload[3];
            out->rot[5] = payload[4];
            out->rot[6] = payload[5];
            out->rot[7] = payload[6];
            out->rot[8] = payload[7];
        }
    } else
        out->flag |= 2;
}
