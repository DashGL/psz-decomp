// FUN_020194ec - readable. matched: src/arm9/FUN_020194ec.c
/* Bind textures and palettes from a texture resource to every model in an NNS_G3d model set. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G3dBindMdlSet(NnsV4G3dResMdlSet *mdl_set, void *res_tex)
{
    u32 mdl_idx;
    s32 all_bound = 1;

    for (mdl_idx = 0; mdl_idx < SDK_V4_VOL_U8(mdl_set->dict.num_entry); mdl_idx++) {
        void *res_mdl = NNSi_V4G3dGetMdlByIdx(mdl_set, mdl_idx);
        all_bound &= NNS_V4_G3dBindMdlTex(res_mdl, res_tex);
        all_bound &= NNS_V4_G3dBindMdlPltt(res_mdl, res_tex);
    }
    return all_bound;
}
