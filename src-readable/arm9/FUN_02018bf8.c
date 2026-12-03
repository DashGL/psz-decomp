// FUN_02018bf8 - readable. matched: src/arm9/FUN_02018bf8.c
/* Attach a material, joint, or visibility animation object to a G3D render object and update hints. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dRenderObjAddAnmObj(NnsV2G3dRenderObj *render_obj, NnsV2G3dAnmObj *anm_obj)
{
    NnsV2G3dAnmHeader *anm_hdr;

    if (!anm_obj)
        return;
    anm_hdr = anm_obj->res_anm;
    if (!anm_hdr)
        return;
    switch (anm_hdr->category0) {
    case NNS_G3D_ANM_CAT_MAT:
        NNSi_G3dUpdateHintVec(&render_obj->hint_mat_anm_exist, anm_obj);
        NNSi_G3dAppendAnmObjToList(&render_obj->anm_mat, anm_obj);
        break;
    case NNS_G3D_ANM_CAT_JNT:
        NNSi_G3dUpdateHintVec(&render_obj->hint_jnt_anm_exist, anm_obj);
        NNSi_G3dAppendAnmObjToList(&render_obj->anm_jnt, anm_obj);
        break;
    case NNS_G3D_ANM_CAT_VIS:
        NNSi_G3dUpdateHintVec(&render_obj->hint_vis_anm_exist, anm_obj);
        NNSi_G3dAppendAnmObjToList(&render_obj->anm_vis, anm_obj);
        break;
    }
}
