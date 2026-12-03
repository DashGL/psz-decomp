// FUN_0201959c - readable. matched: src/arm9/FUN_0201959c.c
/* Release bound texture and palette references from every model in an NNS_G3d model set. */
#include "psz_sdk_arm_v4.h"

void NNS_G3dReleaseMdlSet(NnsV4G3dResMdlSet *mdl_set)
{
    u32 mdl_idx;

    for (mdl_idx = 0; mdl_idx < mdl_set->dict.num_entry; mdl_idx++) {
        void *res_mdl = NNSi_V4G3dGetMdlByIdxConst(mdl_set, mdl_idx);
        NNS_V4_G3dReleaseMdlTex(res_mdl);
        NNS_V4_G3dReleaseMdlPltt(res_mdl);
    }
}
