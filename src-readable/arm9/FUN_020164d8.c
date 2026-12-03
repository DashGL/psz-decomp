// FUN_020164d8 - readable. matched: src/arm9/FUN_020164d8.c
/* Load the current 2D renderer 4x3 matrix and draw an OAM entry via the 3D sprite path, applying H/V flips. */
#include "psz_arm_tail_v1.h"

void NNS_G2dRndCoreAppendOam(At1GxOamAttr *oam)
{
    G3_LoadMtx43(&g_G2dCurRndInstance->cur_mtx_pos);
    if (g_G2dCurRndInstance->flip_enabled) {
        u32 shape = oam->attr01 & 0xc000c000u;
        int pos_x;
        u16 pos_y;

        pos_x = AT1_S16(NNSi_G2dRndIsFlipH(g_G2dCurRndInstance)
                            ? AT1_U16(-(At1_G2dGetOamX(oam) + At1_G2dGetOamSizeXD(shape)))
                            : AT1_U16(At1_G2dGetOamX(oam)));
        pos_y = NNSi_G2dRndIsFlipV(g_G2dCurRndInstance)
                    ? AT1_U16(-(At1_G2dGetOamY(oam) + At1_G2dGetOamSizeYD(shape)))
                    : AT1_U16(At1_G2dGetOamY(oam));

        At1_G2dUpdateOamFlip(oam);

        NNS_G2dDrawSpriteFast(pos_x, AT1_S16(pos_y), -1, AT1_CU32_PTR(oam),
                              g_G2dCurRndInstance->img_proxy_raw + 12,
                              g_G2dCurRndInstance->tex_base_addr,
                              g_G2dCurRndInstance->pltt_base_addr);
    } else
        NNS_G2dDrawSpriteFast(At1_G2dGetOamX(oam), At1_G2dGetOamY(oam), -1, AT1_CU32_PTR(oam),
                              g_G2dCurRndInstance->img_proxy_raw + 12,
                              g_G2dCurRndInstance->tex_base_addr,
                              g_G2dCurRndInstance->pltt_base_addr);
}
