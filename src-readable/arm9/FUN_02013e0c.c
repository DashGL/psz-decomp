// FUN_02013e0c - readable. matched: src/arm9/FUN_02013e0c.c
/* Draw a 2D cell across all active NNS_G2d renderer surfaces, or fast-path the single active surface. */
#include "psz_arm9_final_a.h"

void FaG2d_DrawRendererCell(u32 cell_ptr)
{
    FaG2dRenderer *initial = g_FaG2dStack.renderer;
    FaG2dRndSurfaceNode *surf = initial->surface_list;

    if (initial->opt_flags & 2) {
        if (surf->is_software_sprite) {
            void *cache_ptr = FaG2d_GetRndCache();
            void *mtx_ptr = FaG2d_GetRndMtx();
            FaG2d_SetCoreMtxAndCache(mtx_ptr, cache_ptr);
            FaG2d_DispatchCellDraw(cell_ptr);
        } else {
            FaG2d_SetCoreFlip(initial, g_FaG2dFlipFlags[g_FaG2dStack.stack_pos]);
            FaG2d_SetCoreMtx32(FaG2d_GetRndMtx());
            FaG2d_DispatchCellDraw(cell_ptr);
        }
        return;
    }

    while (surf) {
        if (surf->active_flag) {
            if (surf->is_software_sprite) {
                FaG2dRenderer *renderer = g_FaG2dStack.renderer;
                renderer->cur_surface = surf;
                FaG2d_SetCoreSurface(renderer, surf);
                FaG2d_SetupSoftwareSprite(renderer, surf->sprite_z_ofs, surf->sprite_param);
                FaG2d_BeginCoreRender(renderer);
                {
                    void *cache_ptr = FaG2d_GetRndCache();
                    void *mtx_ptr = FaG2d_GetRndMtx();
                    FaG2d_SetCoreMtxAndCache(mtx_ptr, cache_ptr);
                }
                FaG2d_DispatchCellDraw(cell_ptr);
                g_FaG2dStack.renderer->cur_surface = 0;
                FaG2d_EndCoreRender();
            } else {
                FaG2dRenderer *renderer = g_FaG2dStack.renderer;
                renderer->cur_surface = surf;
                FaG2d_SetCoreSurface(renderer, surf);
                FaG2d_BeginCoreRender(renderer);
                FaG2d_SetCoreFlip(initial, g_FaG2dFlipFlags[g_FaG2dStack.stack_pos]);
                FaG2d_SetCoreMtx32(FaG2d_GetRndMtx());
                FaG2d_DispatchCellDraw(cell_ptr);
                g_FaG2dStack.renderer->cur_surface = 0;
                FaG2d_EndCoreRender();
            }
        }
        surf = surf->next;
    }
}
