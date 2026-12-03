// FUN_0201cc18 - readable. matched: src/arm9/FUN_0201cc18.c
/* Perform default VRAM allocation, texture/palette upload, and model binding for an NNS_G3d resource file. */
#include "psz_arm_tail_v1.h"

int NNS_G3dResDefaultSetup(u32 *res_file)
{
    void *tex_res, *mdl_set;
    int tex_ok, tex4x4_ok, pltt_ok;
    u32 tex_size, tex4x4_size, pltt_size, tex_key, tex4x4_key, pltt_key;

    switch (res_file[0]) {
    case NNS_G3D_SIG_NSBMD:
    case NNS_G3D_SIG_NSBTX:
        tex_ok = 1;
        tex4x4_ok = 1;
        pltt_ok = 1;
        tex_res = NNS_G3dGetTex(res_file);
        if (tex_res) {
            tex_size = NNS_G3dTexGetRequiredSize(tex_res);
            tex4x4_size = NNS_G3dTex4x4GetRequiredSize(tex_res);
            pltt_size = NNS_G3dPlttGetRequiredSize(tex_res);
            if (tex_size) {
                tex_key = g_G3dAllocTexVramFn(tex_size, 0, 0);
                if (!tex_key)
                    tex_ok = 0;
            } else
                tex_key = 0;
            if (tex4x4_size) {
                tex4x4_key = g_G3dAllocTexVramFn(tex4x4_size, 1, 0);
                if (!tex4x4_key)
                    tex4x4_ok = 0;
            } else
                tex4x4_key = 0;
            if (pltt_size) {
                pltt_key = g_G3dAllocPlttVramFn(pltt_size, AT1_G3D_TEX_PLTT_FLAGS(tex_res) & 0x8000, 0);
                if (!pltt_key)
                    pltt_ok = 0;
            } else
                pltt_key = 0;
            if (!tex_ok || !tex4x4_ok || !pltt_ok) {
                if (pltt_ok)
                    g_G3dFreePlttVramFn(pltt_key);
                if (tex4x4_ok)
                    g_G3dFreeTexVramFn(tex4x4_key);
                if (tex_ok)
                    g_G3dFreeTexVramFn(tex_key);
                return 0;
            }
            NNS_G3dTexSetTexKey(tex_res, tex_key, tex4x4_key);
            NNS_G3dPlttSetPlttKey(tex_res, pltt_key);
            NNS_G3dTexLoad(tex_res, 1);
            NNS_G3dPlttLoad(tex_res, 1);
        }
        if (res_file[0] == NNS_G3D_SIG_NSBMD) {
            mdl_set = NNS_G3dGetMdlSet(res_file);
            if (tex_res)
                NNS_G3dBindMdlSet(mdl_set, tex_res);
        }
        return 1;
    case NNS_G3D_SIG_NSBCA:
    case NNS_G3D_SIG_NSBMA:
    case NNS_G3D_SIG_NSBTA:
    case NNS_G3D_SIG_NSBVA:
    case NNS_G3D_SIG_NSBTP:
        return 1;
    default:
        return 0;
    }
}
