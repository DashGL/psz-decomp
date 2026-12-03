// FUN_02019f74 - readable. matched: src/arm9/FUN_02019f74.c
/* Populate an NNS_G3d rendering state from a render object, install callbacks/flags, and execute the SBC draw loop. */
#include "psz_arm_tail_v1.h"

void NNSi_G3dDraw(At1G3dRS *rs, At1G3dRenderObj *render_obj)
{
    AT1_MI_CpuFillFast(0, rs, 0x17c);
    rs->is_mat_cached = 1;
    rs->flag = 1;
    if (render_obj->ptr_user_sbc)
        rs->sbc_ptr = render_obj->ptr_user_sbc;
    else
        rs->sbc_ptr = At1_G3dGetSbc(render_obj->res_mdl);
    rs->render_obj = render_obj;
    rs->res_node_info = At1_G3dGetNodeInfo(render_obj->res_mdl);
    rs->res_mat = At1_G3dGetMat(render_obj->res_mdl);
    rs->res_shp = At1_G3dGetShp(render_obj->res_mdl);
    rs->func_jnt_scale = g_G3dJntScaleFuncTable[render_obj->res_mdl->sbc_type];
    rs->func_jnt_mtx = g_G3dJntMtxFuncTable[render_obj->res_mdl->sbc_type];
    rs->func_tex_mtx = g_G3dTexMtxFuncTable[render_obj->res_mdl->scaling_rule];
    rs->pos_scale = render_obj->res_mdl->pos_scale;
    rs->inv_pos_scale = render_obj->res_mdl->inv_pos_scale;
    if (render_obj->cb_func && render_obj->cb_cmd < 0x20) {
        rs->cb_vec_func[render_obj->cb_cmd] = render_obj->cb_func;
        rs->cb_vec_timing[render_obj->cb_cmd] = render_obj->cb_timing;
    }
    if (render_obj->flag & 1)
        rs->flag |= 0x80;
    if (render_obj->flag & 2)
        rs->flag |= 0x100;
    if (render_obj->flag & 4)
        rs->flag |= 0x200;
    if (render_obj->flag & 8)
        rs->flag |= 0x400;
    if (render_obj->cb_init_func)
        render_obj->cb_init_func(rs);
    NNSi_G3dDrawLoop(rs);
    render_obj->flag &= ~1u;
}
