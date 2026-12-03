// FUN_02016a64 - readable. matched: src/arm9/FUN_02016a64.c
/* Draw a 2D cell through the active renderer core surface with before/after cell callbacks. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dRndCoreDrawCell(void *cell)
{
    NnsV4G2dRndCoreInstance *rnd_core = g_NnsV4G2dCurRndCore;
    NnsV4G2dRndCoreSurface *surface = rnd_core->surface;

    if (!surface->is_active)
        return;
    rnd_core->draw_enable = 1;
    if (surface->before_cell_cb)
        surface->before_cell_cb(g_NnsV4G2dCurRndCore, cell);
    if (g_NnsV4G2dCurRndCore->draw_enable) {
        switch (surface->surface_type) {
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
