// FUN_02018cec - readable. matched: src/arm9/FUN_02018cec.c
/* Remove an animation object from a G3D render object and mark its animation hints dirty. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dRenderObjRemoveAnmObj(NnsV2G3dRenderObj *render_obj, NnsV2G3dAnmObj *anm_obj)
{
    if (NNSi_G3dRemoveAnmObjFromList(&render_obj->anm_mat, anm_obj) ||
        NNSi_G3dRemoveAnmObjFromList(&render_obj->anm_jnt, anm_obj) ||
        NNSi_G3dRemoveAnmObjFromList(&render_obj->anm_vis, anm_obj))
        render_obj->flag |= NNS_G3D_RENDEROBJ_FLAG_HINT_DIRTY;
}
