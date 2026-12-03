// FUN_02013b8c - readable. matched: src/arm9/FUN_02013b8c.c
/* Apply palette/overwrite attributes to an NNS_G2d OAM record and dispatch it to the active surface draw hook. */
#include "psz_arm_tail_v1.h"

void NNSi_G2dRndCoreDrawCell(u8 *oam_rec, int x, int y)
{
    void *pltt_map, *mtx_desc;
    u8 *rnd_ctx, *surface;
    u32 val, stack_idx, prev_word;

    pltt_map = NNSi_G2dRndCoreGetPlttMap(AT1_G2D_RND_CONTEXT);
    if (pltt_map) {
        val = NNS_G2dLookupPlttMap(pltt_map, AT1_U16((AT1_G2D_RND_HALF(oam_rec, 0x3c) & 0xf000) >> 12));
        AT1_G2D_RND_WORD(oam_rec, 0x3c) = (AT1_G2D_RND_WORD(oam_rec, 0x3c) & ~0xf000) | ((val & 15) << 12);
    }
    if (AT1_G2D_RND_VOL_WORD(AT1_G2D_RND_CONTEXT, 0x84)) {
        if (AT1_G2D_RND_WORD(AT1_G2D_RND_CONTEXT, 0x84) & 1)
            AT1_G2D_RND_WORD(oam_rec, 0x3c) = (AT1_G2D_RND_WORD(oam_rec, 0x3c) & ~0xc00) | ((AT1_G2D_RND_HALF(AT1_G2D_RND_CONTEXT, 0x88) & 3) << 10);
        if (AT1_G2D_RND_WORD(AT1_G2D_RND_CONTEXT, 0x84) & 2)
            AT1_G2D_RND_WORD(oam_rec, 0x3c) = (AT1_G2D_RND_WORD(oam_rec, 0x3c) & ~0xf000) | ((AT1_G2D_RND_HALF(AT1_G2D_RND_CONTEXT, 0x8a) & 15) << 12);
        if (AT1_G2D_RND_WORD(AT1_G2D_RND_CONTEXT, 0x84) & 16) {
            prev_word = AT1_G2D_RND_WORD(oam_rec, 0x3c);
            val = ((prev_word << 16) >> 28) + AT1_G2D_RND_HALF(AT1_G2D_RND_CONTEXT, 0x94);
            AT1_G2D_RND_WORD(oam_rec, 0x3c) = (prev_word & ~0xf000) | ((val & 15) << 12);
        }
        if (AT1_G2D_RND_WORD(AT1_G2D_RND_CONTEXT, 0x84) & 4) {
            if (AT1_G2D_RND_WORD(AT1_G2D_RND_CONTEXT, 0x90))
                AT1_G2D_RND_WORD(oam_rec, 0x38) |= 0x1000;
            else
                AT1_G2D_RND_WORD(oam_rec, 0x38) &= ~0x1000;
        }
        if (AT1_G2D_RND_WORD(AT1_G2D_RND_CONTEXT, 0x84) & 8) {
            int saved_pltt = (AT1_G2D_RND_HALF(oam_rec, 0x3c) & 0xf000) >> 12;
            AT1_G2D_RND_WORD(oam_rec, 0x38) = (AT1_G2D_RND_WORD(AT1_G2D_RND_CONTEXT, 0x8c) << 10) | (AT1_G2D_RND_WORD(oam_rec, 0x38) & ~0xc00);
            AT1_G2D_RND_HALF(oam_rec, 0x3c) = (AT1_G2D_RND_HALF(oam_rec, 0x3c) & ~0xf000) | (saved_pltt << 12);
        }
    }
    rnd_ctx = AT1_G2D_RND_CONTEXT;
    surface = AT1_G2D_RND_SURFACE_PTR(rnd_ctx);
    if (!AT1_G2D_RND_DRAW_CB(surface))
        return;
    if (!AT1_G2D_RND_WORD(g_G2dRndCoreStateRaw, 4))
        mtx_desc = g_G2dRndCoreMtxRaw + AT1_G2D_RND_WORD(g_G2dRndCoreStateRaw, 12) * 24;
    else {
        stack_idx = AT1_G2D_RND_WORD(g_G2dRndCoreStateRaw, 12);
        AT1_G2D_RND_VOL_WORD(g_G2dRndCoreTempMtxRaw, 0x18) = AT1_G2D_RND_WORD(g_G2dRndCoreMtxTxRaw, stack_idx * 24);
        AT1_G2D_RND_WORD(g_G2dRndCoreTempMtxRaw, 0x1c) = AT1_G2D_RND_VOL_WORD(g_G2dRndCoreMtxTyRaw, stack_idx * 24);
        mtx_desc = g_G2dRndCoreTempMtxSubRaw;
    }
    AT1_G2D_RND_DRAW_CB(surface)(rnd_ctx, surface, x, y, mtx_desc);
}
