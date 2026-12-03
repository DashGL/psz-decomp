// FUN_020139f4 - readable. matched: src/arm9/FUN_020139f4.c
/* Default 2D renderer before-cell callback: run optional surface culling and user before-cell hook. */
#include "psz_sdk_arm_v4.h"

void NNSi_G2dRndBeforeCellCallback(NnsV4G2dRndCoreInstance *rnd_core, void *cell)
{
    NnsV4G2dRndInstRef *rnd_inst = SDK_V4_PTR(g_NnsV4G2dRndState.cur_renderer);
    NnsV4G2dRndSurfaceCb *surface = rnd_inst->cur_surface;

    if (surface->cull_fn) {
        void *mtx_ptr;
        if (!g_NnsV4G2dRndState.reserved04)
            mtx_ptr = &g_NnsV4G2dMtxStack[g_NnsV4G2dRndState.cur_surface];
        else {
            s32 stack_idx = g_NnsV4G2dRndState.cur_surface;
            g_NnsV4G2dMtxScratch.tx = g_NnsV4G2dMtxStack[stack_idx].tx;
            g_NnsV4G2dMtxScratch.ty = g_NnsV4G2dMtxStack[stack_idx].ty;
            mtx_ptr = g_NnsV4G2dMtxScratch.mtx;
        }
        if (!surface->cull_fn(cell, mtx_ptr, surface)) {
            rnd_core->draw_enable = 0;
            return;
        }
        rnd_core->draw_enable = 1;
    }
    if (surface->before_cell) {
        void *mtx_ptr;
        if (!g_NnsV4G2dRndState.reserved04)
            mtx_ptr = &g_NnsV4G2dMtxStack[g_NnsV4G2dRndState.cur_surface];
        else {
            s32 stack_idx = g_NnsV4G2dRndState.cur_surface;
            g_NnsV4G2dMtxScratch.tx = g_NnsV4G2dMtxStack[stack_idx].tx;
            g_NnsV4G2dMtxScratch.ty = g_NnsV4G2dMtxStack[stack_idx].ty;
            mtx_ptr = g_NnsV4G2dMtxScratch.mtx;
        }
        surface->before_cell(SDK_V4_PTR(g_NnsV4G2dRndState.cur_renderer), surface, cell, mtx_ptr);
    }
}
