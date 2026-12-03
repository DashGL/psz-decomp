// FUN_0201d910 - readable. matched: src/arm9/FUN_0201d910.c
/* Initialize a texture-pattern animation object and populate its material index map. */
#include <psz_sdk_arm_v3.h>

#pragma opt_strength_reduction off

void NNSi_G3dAnmObjInitTexPat(NnsV3G3dAnmObj *anm_obj, NnsV3G3dResTexPatAnm *res_anm, NnsV3G3dResMdlHeader *res_mdl)
{
    u32 idx;
    u16 *entry_offs;

    anm_obj->res_anm = res_anm;
    anm_obj->func_anm = g_NnsG3dAnmTexPatFunc;
    anm_obj->num_map_data = res_mdl->num_mat;
    NNS_V3_MI_FILL16(0, anm_obj->map_data, SDK_V3_U32(anm_obj->num_map_data) * 2);
    entry_offs = res_anm->entry_offsets;
    for (idx = 0; idx < res_anm->num_entries; ++idx) {
        u32 entry_word = NNS_V3_G3D_TEXPAT_WORD(res_anm, entry_offs[idx]);
        anm_obj->map_data[idx] = SDK_V3_U16((entry_word >> 24) | NNS_V3_G3D_ANM_MAP_EXIST_BIT);
    }
}
