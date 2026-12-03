// FUN_020160bc - readable. matched: src/arm9/FUN_020160bc.c
/* Render every OAM entry of a 2D cell onto a surface with affine matrix caching or flip/offset transforms. */
#include "psz_arm9_final_a.h"

void FaG2d_DrawCellToOam(const FaG2dCoreSurface *surface, const FaG2dCellData *cell)
{
    const FaG2dMtx32 *mtx = g_FaG2dRndCore->mtx32 ? g_FaG2dRndCore->mtx32 : &g_FaG2dIdentityMtx32;
    FaG2dMtx22 copy_mtx, local_mtx;
    FaG2dVec2 screen_pos;
    screen_pos.x = mtx->trans.x;
    screen_pos.y = mtx->trans.y;
    screen_pos.x -= surface->view_pos.x;
    screen_pos.y -= surface->view_pos.y;
    const u32 base_tex = g_FaG2dRndCore->base_tex;
    const int affine_mode = FaG2d_CoreIsAffine(g_FaG2dRndCore);
    FaGxOamAttr *temp_oam = &g_FaG2dRndCore->temp_oam;
    u16 oam_idx;

    for (oam_idx = 0; oam_idx < cell->num_oam_attrs; oam_idx++) {
        u32 affine_idx;
        FaG2dCellOam *entry;

        g_FaG2dRndCore->draw_enable = 1;
        entry = &cell->oam_array[oam_idx];
        temp_oam->attr0 = entry->attr0;
        temp_oam->attr1 = entry->attr1;
        temp_oam->attr2 = entry->attr2;

        if (surface->before_draw_oam)
            surface->before_draw_oam(g_FaG2dRndCore, cell, oam_idx);

        if (!g_FaG2dRndCore->draw_enable)
            continue;

        temp_oam->char_no += base_tex;

        if (affine_mode) {
            u32 flip_bits = (temp_oam->flip_v << 1) | temp_oam->flip_h;
            FaG2dRndCore *core = g_FaG2dRndCore;
            FaG2dOamMtxCache *cache = core->mtx_cache;
            affine_idx = cache->affine_idx[flip_bits][surface->surface_type - 1];
            if (affine_idx == 0xffff) {
                if (!flip_bits)
                    affine_idx = core->register_affine(&cache->mtx);
                else {
                    local_mtx = cache->mtx;
                    if (flip_bits & 1) {
                        local_mtx.m00 = -local_mtx.m00;
                        local_mtx.m01 = -local_mtx.m01;
                    }
                    if (flip_bits & 2) {
                        local_mtx.m10 = -local_mtx.m10;
                        local_mtx.m11 = -local_mtx.m11;
                    }
                    affine_idx = core->register_affine(&local_mtx);
                }
                cache->affine_idx[flip_bits][surface->surface_type - 1] = FA_U16(affine_idx);
            }
            copy_mtx.m00 = mtx->mtx.m00;
            copy_mtx.m01 = mtx->mtx.m01;
            copy_mtx.m10 = mtx->mtx.m10;
            copy_mtx.m11 = mtx->mtx.m11;
            FaG2d_TransformOamAffine(&copy_mtx, temp_oam, &screen_pos);
        } else {
            affine_idx = 0xfffe;
            if (g_FaG2dRndCore->flip_flag) {
                u32 shape = FA_OAM_SHAPE(temp_oam);
                u32 hflip = temp_oam->flip_h;
                u32 vflip;
                hflip ^= FaG2d_CoreIsFlipH(g_FaG2dRndCore);
                vflip = temp_oam->flip_v;
                vflip ^= FaG2d_CoreIsFlipV(g_FaG2dRndCore);
                temp_oam->attr01 = (((temp_oam->attr01 & ~0x10000000u) | (hflip << 28)) & ~0x20000000u) | (vflip << 29);
                if (FaG2d_CoreIsFlipH(g_FaG2dRndCore)) {
                    u32 width = FA_OAM_WIDTH(shape);
                    u32 attr_word = temp_oam->attr01;
                    temp_oam->attr01 = (attr_word & 0xfe00ffff) | ((-(width + temp_oam->x) << 23) >> 7);
                }
                if (FaG2d_CoreIsFlipV(g_FaG2dRndCore)) {
                    u32 height = FA_OAM_HEIGHT(shape);
                    FaGxOamAttr *cur_oam = temp_oam;
                    cur_oam->y = -(height + cur_oam->y);
                }
            }
            temp_oam->x += (screen_pos.x >> 12);
            temp_oam->y += (screen_pos.y >> 12);
        }

        if (g_FaG2dRndCore->register_oam(temp_oam, affine_idx, 0) != 1)
            return;

        if (surface->after_draw_oam)
            surface->after_draw_oam(g_FaG2dRndCore, cell, oam_idx);
    }
}
