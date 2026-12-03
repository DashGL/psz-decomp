// FUN_02016b18 - readable. matched: src/arm9/FUN_02016b18.c
/* Draw a 2D cell via the active renderer core surface and mark the affine matrix cache entry as used. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dRndCoreDrawCellEx(void *cell, s32 mtx_cache_idx)
{
    NnsV4G2dRndCoreInstance *rnd_core = g_NnsV4G2dCurRndCore;
    NnsV4G2dRndCoreSurface *surface = rnd_core->surface;

    if (!surface->is_active)
        return;
    rnd_core->draw_enable = 1;
    if (surface->before_cell_cb)
        surface->before_cell_cb(g_NnsV4G2dCurRndCore, cell);
    if (g_NnsV4G2dCurRndCore->draw_enable) {
        if (mtx_cache_idx != -1) {
            s32 surf_bit = surface->surface_type;
            NnsV4G2dMtxCacheState *cache = NNS_V4_G2dGetMtxCacheByIdx(mtx_cache_idx);
            cache->surface_flags = (cache->surface_flags & ~(1 << surf_bit)) | (1 << surf_bit);
        }
        switch (SDK_V4_U32(surface->surface_type)) {
        case 0:
            NNSi_G2dRndCoreDrawCellFast2D(surface, cell);
            break;
        case 1:
        case 2:
            NNS_V4_G2dRndCoreDrawCell3D(surface, cell);
            break;
        case 3:
            break;
        }
    }
    if (surface->after_cell_cb)
        surface->after_cell_cb(g_NnsV4G2dCurRndCore, cell);
}
