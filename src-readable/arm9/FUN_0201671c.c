// FUN_0201671c - readable. matched: src/arm9/FUN_0201671c.c
/* Render each OAM entry of a 2D cell on a fast 2D surface with before/after OAM callbacks. */
#include "psz_sdk_arm_v4.h"

void NNSi_G2dRndCoreDrawCellFast2D(NnsV4G2dRndCoreSurface *surface, NnsV4G2dCellData *cell)
{
    NnsV4G2dRndCoreInstance *rnd_core = g_NnsV4G2dCurRndCore;
    u16 oam_idx;

    for (oam_idx = 0; cell->num_oam_attrs > oam_idx; oam_idx++) {
        NnsV4G2dOamAttr *src_oam;
        void (*oam_cb)(void *, void *, s32);

        g_NnsV4G2dCurRndCore->draw_enable = 1;
        src_oam = &cell->oam_attrs[oam_idx];
        rnd_core->cur_oam.attr0 = src_oam->attr0;
        rnd_core->cur_oam.attr1 = src_oam->attr1;
        rnd_core->cur_oam.attr2 = src_oam->attr2;
        oam_cb = surface->before_oam_cb;
        if (oam_cb)
            oam_cb(g_NnsV4G2dCurRndCore, cell, oam_idx);
        if (g_NnsV4G2dCurRndCore->draw_enable)
            NNS_V4_G2dRndCoreAppendOam(&rnd_core->cur_oam);
        oam_cb = surface->after_oam_cb;
        if (oam_cb)
            oam_cb(g_NnsV4G2dCurRndCore, cell, oam_idx);
    }
}
