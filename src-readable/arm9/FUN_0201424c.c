// FUN_0201424c - readable. matched: src/arm9/FUN_0201424c.c
/* Initialize a 2D renderer instance, clear its overwrite/callback state, and reset global affine/OAM caches. */
#include "psz_sdk_arm_v4.h"

void *NNS_G2dInitRenderer(NnsV4G2dRendererInstance *rnd)
{
    s32 slot_idx;

    NNS_V4_G2dInitRndCore(rnd);
    rnd->surface_list = 0;
    rnd->opt_flag = 0;
    rnd->overwrite_enable_flag = 0;
    rnd->overwrite_pltt_no = 0;
    rnd->overwrite_priority = 0;
    rnd->overwrite_mosaic = 0;
    rnd->overwrite_obj_mode = 0;
    rnd->pad8a = 0;
    rnd->cb_before_cell = 0;
    rnd->cb_after_cell = 0;
    rnd->cur_z_offset = 0;
    g_NnsV4G2dRndState.cur_surface = 0;
    g_NnsV4G2dMtxCacheTag = NNS_V4_G2D_RND_CACHE_INVALID;
    for (slot_idx = 0; slot_idx < NNS_V4_G2D_MTX_ENTRY_COUNT; slot_idx++)
        NNS_V4_MI_FILL_FAST_U32(~0u, g_NnsV4G2dMtxCacheBuf[slot_idx].affine_data, NNS_V4_G2D_MTX_AFFINE_SIZE);
    g_NnsV4G2dRndState.cur_mtx_idx = 0;
    g_NnsV4G2dRndState.cur_flip_flags = 0;
    NNS_V4_MI_FILL_FAST_U32(0, g_NnsV4G2dRndState.oam_work_buf, NNS_V4_G2D_OAM_BUF_SIZE);
    g_NnsV4G2dRndState.reserved04 = 0;
    return &g_NnsV4G2dRndState;
}
