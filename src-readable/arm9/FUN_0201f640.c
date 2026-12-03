// FUN_0201f640 - readable. matched: src/arm9/FUN_0201f640.c
/* Initialize a texture-pattern (NSBTP) animation object by mapping animation tracks to model material IDs. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dAnmInitNsBtp(NnsV4G3dAnmObjMap *anm_obj, u8 *res_anm, NnsV4G3dResMdlMatRef *res_mdl)
{
    u32 track_idx;
    u8 *mat_block;

    if (res_mdl && res_mdl->ofs_mat)
        mat_block = SDK_V4_ADD_BYTES(res_mdl, res_mdl->ofs_mat);
    else
        mat_block = 0;
    anm_obj->func_anm = g_NnsV4G3dFuncAnmTexPat;
    anm_obj->num_map_data = res_mdl->num_mat;
    NNS_V4_MI_FILL16(0, anm_obj->map_data, SDK_V4_U32(anm_obj->num_map_data) * 2);
    for (track_idx = 0; track_idx < res_anm[9]; ++track_idx) {
        void *mat_name = NNSi_V4G3dGetDictNameByIdx(SDK_V4_ADD_BYTES(res_anm, 8), track_idx);
        s32 mat_idx;
        if (mat_block)
            mat_idx = NNS_V4_G3dGetDictIdxByName(mat_block + 4, mat_name);
        else
            mat_idx = -1;
        if (mat_idx >= 0)
            anm_obj->map_data[mat_idx] = SDK_V4_U16(track_idx | NNS_V4_G3D_ANM_MAP_VALID_BIT);
    }
}
