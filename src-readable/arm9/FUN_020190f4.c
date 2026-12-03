// FUN_020190f4 - readable. matched: src/arm9/FUN_020190f4.c
/* Bind all texture references in an NNS_G3d model resource to matching textures in a texture resource. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G3dBindMdlTex(void *res_mdl, void *res_tex)
{
    NnsV4G3dMatBlockHdr *mat_block = SDK_V4_PTR(NNSi_V4G3dGetMdlMatBlock(res_mdl));
    NnsV4G3dDictHeader *tex_dict = SDK_V4_ADD_BYTES(mat_block, mat_block->ofs_tex_dict);
    u32 dict_idx;
    s32 all_bound = 1;

    for (dict_idx = 0; dict_idx < SDK_V4_VOL_U8(tex_dict->num_entry); dict_idx++) {
        void *tex_name = NNSi_V4G3dGetDictNameByIdx(tex_dict, dict_idx);
        void *tex_data = (res_tex == 0) ? 0 : NNS_V4_G3dGetDictDataByName(SDK_V4_ADD_BYTES(res_tex, 0x3c), tex_name);
        if (tex_data) {
            u8 *bind_entry = NNSi_V4G3dGetDictDataByIdx(tex_dict, dict_idx);
            if (!(bind_entry[3] & 1))
                NNS_V4_G3dBindMdlTexEntry(SDK_V4_U8_PTR(mat_block), bind_entry, res_tex, tex_data);
        } else
            all_bound = 0;
    }
    return all_bound;
}
