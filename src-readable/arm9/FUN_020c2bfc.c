// FUN_020c2bfc - readable. matched: src/arm9/FUN_020c2bfc.c
/* Reset a BG layer and queue asynchronous loads for its character, palette, and screen channels. */
#include <psz_engine_v5.h>

void G2dBgLayer_LoadAsync(G2dBgLayerOwner *owner, const void *base_path,
                          u32 target_bg, u32 char_base, u32 scrn_base)
{
    G2dResMgrOwner *res_mgr;

    G2dBgLayer_Reset(owner->data);
    owner->data->target_bg = target_bg;
    owner->data->char_base = char_base;
    owner->data->scrn_base = scrn_base;
    res_mgr = G2dResMgr_GetInstance();
    G2dResMgr_LoadChan0Async(res_mgr, ENG5_TO_PTR(&owner->data->buf_chan2),
                             base_path, ENG5_PTR_TO_U32(owner->data));
    G2dResMgr_LoadChan2Async(res_mgr, ENG5_TO_PTR(&owner->data->buf_chan2),
                             base_path, ENG5_PTR_TO_U32(owner->data));
    G2dResMgr_LoadChan1Async(res_mgr, ENG5_TO_PTR(&owner->data->buf_chan2),
                             base_path, ENG5_PTR_TO_U32(owner->data));
}
