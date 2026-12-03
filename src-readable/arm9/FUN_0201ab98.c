// FUN_0201ab98 - readable. matched: src/arm9/FUN_0201ab98.c
/* Execute the NNS_G3d SBC NODEDESC command: evaluate joint TRS animation, run callbacks, and update matrix stack. */
#define FA_SELF_0201AB98
#include "psz_arm9_final_a.h"

void FaG3d_SbcCmdNodeDesc(FaG3dRS *rs, u32 mode)
{
    u32 cmd_size = 4;
    u32 node_idx = rs->cmd[1];
    int stage, skip;

    rs->current_node_desc = FA_U8(node_idx);
    rs->flag |= 0x10;
    if (rs->flag & 0x400) {
        if (mode == 0x40 || mode == 0x60)
            ++cmd_size;
        if (mode == 0x20 || mode == 0x60) {
            ++cmd_size;
            if (!(rs->flag & 0x100)) {
                u32 mtx_idx = rs->cmd[4];
                FaG3d_GeBufferOpN(0x14, &mtx_idx, 1);
            }
        }
        rs->cmd += cmd_size;
        return;
    }

    if (mode == 0x40 || mode == 0x60) {
        u32 mtx_idx;
        ++cmd_size;
        if (mode == 0x40)
            mtx_idx = rs->cmd[4];
        else
            mtx_idx = rs->cmd[5];
        if (!(rs->flag & 0x100))
            FaG3d_GeBufferOpN(0x14, &mtx_idx, 1);
    }

    rs->jnt_anm_result = &rs->tmp_jnt_anm_result;
    stage = rs->cb_nodedesc ? rs->cb_nodedesc_timing : 0;
    if (stage == 1) {
        rs->flag &= ~0x40;
        rs->cb_nodedesc(rs);
        stage = rs->cb_nodedesc ? rs->cb_nodedesc_timing : 0;
        skip = rs->flag & 0x40;
    } else
        skip = 0;

    if (!skip) {
        FaG3dJntAnmResult *jnt_res;
        int cached;
        FaG3dRenderObj *render_obj = rs->render_obj;
        FaG3dJntAnmResult *rec_tbl = render_obj->rec_jnt_anm;
        if (rec_tbl) {
            jnt_res = &rec_tbl[node_idx];
            cached = (rs->flag & 0x80) ? 0 : 1;
        } else {
            jnt_res = &rs->tmp_jnt_anm_result;
            cached = 0;
        }
        if (!cached) {
            jnt_res->flag = 0;
            render_obj = rs->render_obj;
            if (!render_obj->anm_jnt || !render_obj->func_blend_jnt(jnt_res, render_obj->anm_jnt, node_idx)) {
                u8 *node_rec = FaG3d_GetNodeDataByIdx(rs->res_node_info, node_idx);
                u8 *data_ptr = node_rec + 4;
                if (FA_U16_AT(node_rec, 0) & 1)
                    jnt_res->flag |= 4;
                else {
                    jnt_res->trans[0] = FA_U32_AT(data_ptr, 0);
                    jnt_res->trans[1] = FA_U32_AT(data_ptr, 4);
                    jnt_res->trans[2] = FA_U32_AT(data_ptr, 8);
                    data_ptr += 12;
                }
                if (FA_U16_AT(node_rec, 0) & 2)
                    jnt_res->flag |= 2;
                else if (FA_U16_AT(node_rec, 0) & 8) {
                    int pivot_axis = (FA_U16_AT(node_rec, 0) & 0xf0) >> 4;
                    int val_a = FA_S16_AT(data_ptr, 0);
                    int val_b = FA_S16_AT(data_ptr, 2);
                    MI_Zero36B(jnt_res->rot);
                    jnt_res->rot[pivot_axis] = (FA_U16_AT(node_rec, 0) & 0x100) ? -0x1000 : 0x1000;
                    jnt_res->rot[g_FaG3dPivotAxisTbl[pivot_axis][0]] = val_a;
                    jnt_res->rot[g_FaG3dPivotAxisTbl[pivot_axis][1]] = val_b;
                    jnt_res->rot[g_FaG3dPivotAxisTbl[pivot_axis][2]] = (FA_U16_AT(node_rec, 0) & 0x200) ? -val_b : val_b;
                    jnt_res->rot[g_FaG3dPivotAxisTbl[pivot_axis][3]] = (FA_U16_AT(node_rec, 0) & 0x400) ? -val_a : val_a;
                    data_ptr += 4;
                } else {
                    jnt_res->rot[0] = FA_S16_AT(node_rec, 2);
                    jnt_res->rot[1] = FA_S16_AT(data_ptr, 0);
                    jnt_res->rot[2] = FA_S16_AT(data_ptr, 2);
                    jnt_res->rot[3] = FA_S16_AT(data_ptr, 4);
                    jnt_res->rot[4] = FA_S16_AT(data_ptr, 6);
                    jnt_res->rot[5] = FA_S16_AT(data_ptr, 8);
                    jnt_res->rot[6] = FA_S16_AT(data_ptr, 10);
                    jnt_res->rot[7] = FA_S16_AT(data_ptr, 12);
                    jnt_res->rot[8] = FA_S16_AT(data_ptr, 14);
                    data_ptr += 16;
                }
                rs->func_jnt_scale(jnt_res, data_ptr, rs->cmd, FA_U16_AT(node_rec, 0));
            }
        }
        rs->jnt_anm_result = jnt_res;
    }

    if (stage == 2) {
        rs->flag &= ~0x40;
        rs->cb_nodedesc(rs);
        stage = rs->cb_nodedesc ? rs->cb_nodedesc_timing : 0;
        skip = rs->flag & 0x40;
    } else
        skip = 0;

    if (!skip && !(rs->flag & 0x100))
        rs->func_jnt_sr(rs->jnt_anm_result);
    rs->jnt_anm_result = 0;

    if (stage == 3) {
        rs->flag &= ~0x40;
        rs->cb_nodedesc(rs);
        skip = rs->flag & 0x40;
    } else
        skip = 0;

    if (mode == 0x20 || mode == 0x60) {
        ++cmd_size;
        if (!skip && !(rs->flag & 0x100)) {
            u32 mtx_idx = rs->cmd[4];
            FaG3d_GeBufferOpN(0x13, &mtx_idx, 1);
        }
    }
    rs->cmd += cmd_size;
}
