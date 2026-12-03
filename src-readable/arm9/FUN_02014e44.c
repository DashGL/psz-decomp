// FUN_02014e44 - readable. matched: src/arm9/FUN_02014e44.c
/* Draw an OAM sprite quad via the 3D geometry engine using computed texture UVs and optional affine centering. */
#include "psz_arm_tail_v1.h"

void NNS_G2dDrawSpriteFast(int x, int y, int z, const u32 *oam, const void *tex_img, u32 tex_base, u32 pltt_base)
{
    u32 uv_rect[6];
    u32 attr, mode;

    NNSi_G2dSetupSpriteTexUV(oam, tex_img, tex_base, pltt_base, uv_rect);

    attr = oam[0];
    mode = attr & 0x300;
    if (mode != 0x100 && mode != 0x300)
        mode |= attr & 0x30000000u;
    if (mode == 0x300) {
        u32 shape_size = attr & 0xc000c000u;
        int half_w = At1_G2dGetOamWidth(shape_size) >> 1;
        int half_h = At1_G2dGetOamHeight(shape_size) >> 1;
        At1_G3Translate((x + half_w) << 12, (y + half_h) << 12, At1_G2dSoftSpriteZ(z));
    } else
        At1_G3Translate(x << 12, y << 12, At1_G2dSoftSpriteZ(z));

    At1_G3Scale(uv_rect[4] << 12, uv_rect[5] << 12, 0x1000);
    AT1_REG_BEGIN_VTXS = 1;

    At1_G3TexCoord(uv_rect[0], uv_rect[3]);
    AT1_REG_VTX_10 = 0x10000;

    At1_G3TexCoord(uv_rect[2], uv_rect[3]);
    AT1_REG_VTX_10 = 0x10040;

    At1_G3TexCoord(uv_rect[2], uv_rect[1]);
    AT1_REG_VTX_10 = 0x40;

    At1_G3TexCoord(uv_rect[0], uv_rect[1]);
    AT1_REG_VTX_10 = 0;

    AT1_REG_END_VTXS = 0;

    if (g_G2dSoftSpriteZState[2])
        g_G2dSoftSpriteZState[1] += g_G2dSoftSpriteZStep;
}
