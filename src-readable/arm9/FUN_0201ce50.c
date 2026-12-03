// FUN_0201ce50 - readable. matched: src/arm9/FUN_0201ce50.c
/* Release VRAM texture and palette allocations for BMD0/BTX0 NNS_G3d resource files. */
#include "psz_sdk_arm_v4.h"

void NNS_G3dResDefaultRelease(u32 *res_file)
{
    void *tex_key, *tex4x4_key;
    void *mdl_or_pltt;
    void *res_tex;

    switch (*res_file) {
    case NNS_V4_G3D_FOURCC_BMD0:
        mdl_or_pltt = NNS_G3dGetMdlSet(res_file);
        if (NNS_V4_G3dGetTex(res_file))
            NNS_G3dReleaseMdlSet(mdl_or_pltt);
    case NNS_V4_G3D_FOURCC_BTX0:
        res_tex = NNS_V4_G3dGetTex(res_file);
        if (res_tex) {
            mdl_or_pltt = NNS_V4_G3dTexReleasePlttKey(res_tex);
            NNS_V4_G3dTexReleaseTexKey(res_tex, &tex_key, &tex4x4_key);
            if (mdl_or_pltt)
                g_NnsV4G3dFreePlttVramCb(mdl_or_pltt);
            if (tex4x4_key)
                g_NnsV4G3dFreeTexVramCb(tex4x4_key);
            if (tex_key)
                g_NnsV4G3dFreeTexVramCb(tex_key);
        }
        break;
    case NNS_V4_G3D_FOURCC_BCA0:
    case NNS_V4_G3D_FOURCC_BMA0:
    case NNS_V4_G3D_FOURCC_BTA0:
    case NNS_V4_G3D_FOURCC_BVA0:
    case NNS_V4_G3D_FOURCC_BTP0:
        break;
    }
}
