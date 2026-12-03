// FUN_02018a84 - readable. matched: src/arm9/FUN_02018a84.c
/* Zero a NitroSystem G3D render object, install default blend callbacks, and bind its model. */
#include <psz_sdk_arm_v2.h>

void *NNS_G3dRenderObjInit(NnsV2G3dRenderObj *render_obj, void *res_mdl)
{
    void *vis_blend_fn;

    NNS_V2_MI_FILL32(0, render_obj, NNS_G3D_RENDEROBJ_SIZE);
    render_obj->func_blend_mat = *g_NnsG3dDefaultBlendMat;
    render_obj->func_blend_jnt = *g_NnsG3dDefaultBlendJnt;
    vis_blend_fn = *g_NnsG3dDefaultBlendVis;
    render_obj->func_blend_vis = vis_blend_fn;
    render_obj->res_mdl = res_mdl;
    return vis_blend_fn;
}
