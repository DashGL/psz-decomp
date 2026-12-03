// FUN_02019360 - readable. matched: src/arm9/FUN_02019360.c
/* Bind all palette references in an NNS_G3d model resource to matching palettes in a texture resource. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G3dBindMdlPltt(void *res_mdl, void *res_tex)
{
    NnsV4G3dMatBlockHdr *mat_block = SDK_V4_PTR(NNSi_V4G3dGetMdlMatBlock(res_mdl));
    NnsV4G3dTexResLoad *tex_hdr = res_tex;
    NnsV4G3dDictHeader *pltt_dict = SDK_V4_ADD_BYTES(mat_block, mat_block->ofs_pltt_dict);
    u32 dict_idx;
    s32 all_bound = 1;

    for (dict_idx = 0; dict_idx < SDK_V4_VOL_U8(pltt_dict->num_entry); dict_idx++) {
        void *pltt_name = NNSi_V4G3dGetDictNameByIdx(pltt_dict, dict_idx);
        NnsV4G3dPlttData *pltt_data = (tex_hdr && tex_hdr->ofs_pltt_dict)
            ? NNS_V4_G3dGetDictDataByName(SDK_V4_ADD_BYTES(tex_hdr, tex_hdr->ofs_pltt_dict), pltt_name)
            : 0;
        if (pltt_data) {
            NnsV4G3dPlttBindDesc *bind_desc = NNSi_V4G3dGetDictDataByIdx(pltt_dict, dict_idx);
            if (!(bind_desc->bound_flag & 1))
                NNSi_G3dBindMdlPlttEntry(SDK_V4_U8_PTR(mat_block), bind_desc, res_tex, pltt_data);
        } else
            all_bound = 0;
    }
    return all_bound;
}
