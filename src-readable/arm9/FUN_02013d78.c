// FUN_02013d78 - readable. matched: src/arm9/FUN_02013d78.c
/* Dispatch the active 2D renderer surface's multicell draw callback with the current transform matrix. */
#include <psz_sdk_arm_v3.h>

void NNSi_G2dRndDrawMultiCell(s32 unused_arg, s32 mc_data, s32 extra_arg)
{
    NnsV3G2dRndInstance *renderer = g_NnsG2dRndState.renderer;
    NnsV3G2dRndSurface *surface = renderer->cur_surface;
    void *mtx_ptr;

    if (!surface->draw_mc_cb)
        return;
    if (g_NnsG2dRndState.is_2d_only) {
        g_NnsG2dRndIdentityMtx.tx = g_NnsG2dRndMtxStack2D[g_NnsG2dRndState.mtx_stack_idx].m[4];
        g_NnsG2dRndIdentityMtx.ty = g_NnsG2dRndMtxStack2D[g_NnsG2dRndState.mtx_stack_idx].m[5];
        mtx_ptr = g_NnsG2dRndIdentityMtx.m;
    } else
        mtx_ptr = &g_NnsG2dRndMtxStack2D[g_NnsG2dRndState.mtx_stack_idx];
    surface->draw_mc_cb(renderer, surface, mc_data, extra_arg, mtx_ptr);
}
