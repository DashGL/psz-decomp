// FUN_0201f974 - readable. matched: src/arm9/FUN_0201f974.c
/* Evaluate a texture-pattern animation frame and apply its texture and optional palette to mat_result. */
#include <psz_sdk_arm_v3.h>

void NNSi_G3dAnmCalcTexPat(void *mat_result, NnsV3G3dAnmObj *anm_obj, s32 mat_idx)
{
    void *res_anm = anm_obj->res_anm;
    u8 *fv_entry = NNSi_G3dTexPatGetFV(res_anm, SDK_V3_U16(mat_idx), SDK_V3_U16(anm_obj->frame >> FX32_SHIFT));
    void *tex_name = NNSi_G3dTexPatGetTexName(res_anm, fv_entry[2]);

    NNSi_G3dSetTexPatTex(anm_obj->res_tex, tex_name, mat_result);
    if (fv_entry[3] != NNS_V3_G3D_TEXPAT_NO_PLTT) {
        void *pltt_name = NNSi_G3dTexPatGetPlttName(res_anm, fv_entry[3]);
        NNSi_G3dSetTexPatPltt(anm_obj->res_tex, SDK_V3_U32(pltt_name), mat_result);
    }
}
