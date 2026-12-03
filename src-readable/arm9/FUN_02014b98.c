// FUN_02014b98 - readable. matched: src/arm9/FUN_02014b98.c
/* Program GX texture/palette parameters and compute quad UVs and dimensions for a 3D software-sprite OAM. */
#include "psz_arm9_final_a.h"

void FaG2d_CalcOamTexUv(const FaGxOamAttr *oam, const FaG2dTexAttr *tex_attr, u32 image_base, u32 palette_base, FaG2dSpriteUvOut *out_uv)
{
    u32 shape = FaG2d_GetOamShape(oam);
    u16 char_no = oam->char_no;
    u32 flip_h, flip_v;
    u16 palette_idx;
    u32 color_fmt;

    out_uv->sx = FaG2d_GetOamSizeXUnk(shape);
    out_uv->sy = FaG2d_GetOamSizeYUnk(shape);

    if (!tex_attr->mapping_type) {
        FA_REG_TEXIMAGE_PARAM = ((image_base >> 3) | (tex_attr->fmt << 26)) | 0x40000000u
                                | (tex_attr->tex_size_s << 20) | (tex_attr->tex_size_t << 23)
                                | (tex_attr->pltt_color0 << 29);
        if (tex_attr->fmt == 4)
            char_no >>= 1;
        out_uv->u0 = (char_no & (g_FaTexWidthBlocks[tex_attr->tex_size_s] - 1)) << 15;
        out_uv->v0 = (FA_S32(char_no) >> tex_attr->tex_size_s) << 15;
    } else {
        u32 tex_addr = image_base + (char_no << ((FA_S32(tex_attr->mapping_type & 0x00700000u) >> 20) + 5));
        u16 shape_idx = FA_U16(FA_S32(shape & 0x0000c000u) >> 14);
        u16 size_idx = FA_U16((shape & 0xc0000000u) >> 30);
        FA_REG_TEXIMAGE_PARAM = (tex_attr->fmt << 26) | (tex_addr >> 3) | 0x40000000u
                                | (g_FaTexSizeSTbl[shape_idx][size_idx] << 20)
                                | (g_FaTexSizeTTbl[shape_idx][size_idx] << 23)
                                | (tex_attr->pltt_color0 << 29);
        out_uv->u0 = 0;
        out_uv->v0 = 0;
    }

    out_uv->u1 = out_uv->u0 + (out_uv->sx << 12);
    out_uv->v1 = out_uv->v0 + (out_uv->sy << 12);

    flip_v = oam->flip_v;
    flip_h = oam->flip_h;
    if (flip_h) {
        s32 swap_u = out_uv->u0;
        out_uv->u0 = out_uv->u1;
        out_uv->u1 = swap_u;
    }
    if (flip_v) {
        s32 swap_v = out_uv->v0;
        out_uv->v0 = out_uv->v1;
        out_uv->v1 = swap_v;
    }
    if (g_FaG2dUvAdjustHook)
        g_FaG2dUvAdjustHook(&out_uv->u0, &out_uv->v0, &out_uv->u1, &out_uv->v1, flip_h, flip_v);

    palette_idx = oam->color_param;
    color_fmt = g_FaOamColorFmtTbl[oam->color_mode];
    {
        u32 pltt_off = palette_idx;
        if (tex_attr->pltt_use)
            pltt_off <<= 9;
        else if (color_fmt == 4)
            pltt_off = 0;
        else
            pltt_off <<= 5;
        FA_REG_TEXPLTT_BASE = (palette_base + pltt_off) >> (4 - (color_fmt == 2));
    }
}
