// FUN_020c3120 - readable. matched: src/arm9/FUN_020c3120.c
/* Configure main and sub 2D render surfaces (256x192 bounds and OAM callbacks) on renderer. */
#include "psz_upper_v7.h"
#pragma opt_dead_assignments off

void Render2d_InitDualSurfaces(void *renderer, UpperRender2dSurface *main_surf, UpperRender2dSurface *sub_surf)
{
    UpperVec2 main_origin;
    UpperVec2 sub_origin;
    NnsG2d_InitRenderSurface(main_surf);
    NnsG2d_InitRenderSurface(sub_surf);
    crt_clear(UPPER7_TO_U8_PTR(&main_origin), sizeof(main_origin));
    main_surf->origin_x = main_origin.x;
    main_surf->origin_y = main_origin.y;
    main_surf->width_fx = UPPER_RES2D_SCREEN_W_FX;
    main_surf->height_fx = UPPER_RES2D_SCREEN_H_FX;
    main_surf->cb_begin = UPPER7_FN_TO_U32(Render2d_MainBeginCb);
    main_surf->cb_end = UPPER7_FN_TO_U32(Render2d_MainEndCb);
    main_surf->cb_flush = UPPER7_FN_TO_U32(Render2d_FlushCb);
    main_surf->screen_id = 1;
    sub_origin = g_SubScreenOrigin;
    UPPER7_COPY_VEC2(sub_surf, &sub_origin);
    sub_surf->width_fx = UPPER_RES2D_SCREEN_W_FX;
    sub_surf->height_fx = UPPER_RES2D_SCREEN_H_FX;
    sub_surf->cb_begin = UPPER7_FN_TO_U32(Render2d_SubBeginCb);
    sub_surf->cb_end = UPPER7_FN_TO_U32(Render2d_SubEndCb);
    sub_surf->cb_flush = UPPER7_FN_TO_U32(Render2d_FlushCb);
    sub_surf->screen_id = 2;
    NnsG2d_InitRenderer(renderer);
    NnsG2d_AddRendererTargetSurface(renderer, main_surf);
    NnsG2d_AddRendererTargetSurface(renderer, sub_surf);
}
