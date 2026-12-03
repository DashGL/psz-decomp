// FUN_020168f4 - readable. matched: src/arm9/FUN_020168f4.c
/* Begin a 2D renderer core pass: set active core, configure projection/texture base offsets for 3D or 2D surface. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dRndCoreBeginRendering(NnsV4G2dRndCoreInstance *rnd_core)
{
    s32 surf_type;

    g_NnsV4G2dCurRndCore = rnd_core;
    surf_type = rnd_core->surface->surface_type;
    if (!surf_type) {
        NnsV4G2dRndCoreSurface *surface;
        void *img_proxy;
        void *pltt_proxy;

        G3_REG_MTX_MODE = G3_MTXMODE_PROJECTION;
        G3_REG_MTX_PUSH = 0;
        surface = rnd_core->surface;
        G3_V4_SetMtxTrans(-surface->view_x, -surface->view_y, 0);
        G3_REG_MTX_MODE = G3_MTXMODE_POSITION;
        img_proxy = g_NnsV4G2dCurRndCore->img_proxy;
        rnd_core->base_2d_char_ofs = NNS_V4_G2dImgProxyIsLoaded(img_proxy, 0) ? NNS_V4_G2dImgProxyGetAddr(img_proxy, 0) : 0;
        pltt_proxy = g_NnsV4G2dCurRndCore->pltt_proxy;
        rnd_core->base_2d_pltt_ofs = NNS_V4_G2dPlttProxyIsLoaded(pltt_proxy, 0) ? NNS_V4_G2dPlttProxyGetAddr(pltt_proxy, 0) : 0;
    } else {
        s32 *img_proxy = rnd_core->img_proxy;
        u32 base_addr;

        if (!NNS_V4_G2dImgProxyIsLoaded(img_proxy, surf_type))
            base_addr = 0;
        else {
            u32 vram_ofs = NNS_V4_G2dImgProxyGetAddr(img_proxy, surf_type);
            base_addr = vram_ofs >> (((img_proxy[8] & 0x700000) >> 20) + 5);
        }
        g_NnsV4G2dCurRndCore->base_tex_addr = base_addr;
    }
}
