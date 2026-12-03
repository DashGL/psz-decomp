// FUN_0201f758 - readable. matched: src/arm9/FUN_0201f758.c
/* Initialize a texture-SRT (NSBTA) animation object by mapping animation tracks to model material IDs. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dAnmInitNsBta(NnsV4G3dAnmObjTexSrt *anm_obj, const NnsV4G3dResTexSrtAnm *res_anm,
                          const NnsV4G3dResMdlMatRef *res_mdl)
{
    u32 track_idx;
    void *mat_block = NNSi_V4G3dGetMdlMatBlockConst(res_mdl);

    anm_obj->func_anm = g_NnsV4G3dFuncAnmTexSrt;
    anm_obj->num_map_data = res_mdl->num_mat;
    anm_obj->res_anm = res_anm;
    NNS_V4_MI_FILL16(0, &anm_obj->map_data[0], SDK_V4_U32(anm_obj->num_map_data) * 2);

    for (track_idx = 0; track_idx < res_anm->dict.num_entry; ++track_idx) {
        const void *mat_name = NNSi_V4G3dGetDictNameConst(&res_anm->dict, track_idx);
        s32 mat_idx = NNSi_V4G3dFindMatIdxByName(mat_block, mat_name);
        if (mat_idx >= 0)
            anm_obj->map_data[mat_idx] = SDK_V4_U16(track_idx | NNS_V4_G3D_ANM_MAP_VALID_BIT);
    }
}
