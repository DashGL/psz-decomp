// FUN_0201f170 - readable. matched: src/arm9/FUN_0201f170.c
/* Initialize an NNS_G3d material-color animation object and build its animation-to-material index map. */
#include "psz_arm_tail_v1.h"

void NNSi_G3dInitMatColorAnmObj(At1G3dAnmObj *anm_obj, const At1G3dResAnmHdr *res_anm, const At1G3dResMdlSmall *res_mdl)
{
    u32 idx;
    const At1G3dResMatHdr *mat_hdr;

    if (res_mdl && res_mdl->ofs_mat)
        mat_hdr = AT1_CPTR(AT1_CU8_PTR(res_mdl) + res_mdl->ofs_mat);
    else
        mat_hdr = 0;

    anm_obj->func_anm = g_G3dMatColorAnmFunc;
    anm_obj->num_map_data = res_mdl->num_mat;
    AT1_MI_FILL16_U8(0, &anm_obj->map_data[0], 2 * anm_obj->num_map_data);

    for (idx = 0; idx < res_anm->dict.num_entry; ++idx) {
        const At1G3dResName *entry_name = At1_G3dGetResNameByIdx(&res_anm->dict, idx);
        s32 mat_idx = At1_G3dGetMatIdxByName(mat_hdr, entry_name);
        if (mat_idx >= 0)
            anm_obj->map_data[mat_idx] = AT1_U16(idx | 0x100);
    }
}
