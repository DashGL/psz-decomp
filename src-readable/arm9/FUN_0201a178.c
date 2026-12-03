// FUN_0201a178 - readable. matched: src/arm9/FUN_0201a178.c
/* Rebuild dirty animation hints on a RenderObj and invoke SBC rendering with a temporary RS if needed. */
#include <psz_sdk_arm_v3.h>

void NNS_G3dDraw(NnsV3G3dRenderObj *render_obj)
{
    u8 local_rs[0x17c];

    if ((render_obj->flag & NNS_V3_G3D_RENDEROBJ_HINT_DIRTY) == NNS_V3_G3D_RENDEROBJ_HINT_DIRTY) {
        NNS_V3_MI_FILL32(0, &render_obj->hint_mat_anm_exist, 4);
        NNS_V3_MI_FILL32(0, &render_obj->hint_jnt_anm_exist, 4);
        NNS_V3_MI_FILL32(0, &render_obj->hint_vis_anm_exist, 4);
        if (render_obj->anm_mat)
            NNSi_G3dRenderObjUpdateHint(&render_obj->hint_mat_anm_exist, render_obj->anm_mat);
        if (render_obj->anm_jnt)
            NNSi_G3dRenderObjUpdateHint(&render_obj->hint_jnt_anm_exist, render_obj->anm_jnt);
        if (render_obj->anm_vis)
            NNSi_G3dRenderObjUpdateHint(&render_obj->hint_vis_anm_exist, render_obj->anm_vis);
        render_obj->flag &= ~NNS_V3_G3D_RENDEROBJ_HINT_DIRTY;
    }
    if (g_NnsG3dCurRS) {
        NNSi_G3dDraw(g_NnsG3dCurRS, render_obj);
        return;
    }
    g_NnsG3dCurRS = SDK_V3_PTR(local_rs);
    NNSi_G3dDraw(local_rs, render_obj);
    g_NnsG3dCurRS = 0;
}
