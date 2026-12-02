// FUN_020c1f94 - readable. matched: src/arm9/FUN_020c1f94.c
/* Construct the 2D graphics resource manager and initialize its three image proxies. */
#include <psz_engine_v4.h>

G2dResMgr *G2dResMgr_Ctor(G2dResMgr *mgr)
{
    s32 bank_idx;

    mgr->slots = 0;
    mgr->_unk4c = 0;
    mgr->_unk50 = 0;
    for (bank_idx = 0; bank_idx < G2D_RES_BANK_COUNT; bank_idx++)
        mgr->bank_flags[bank_idx] = 0;
    for (bank_idx = 0; bank_idx < G2D_RES_BANK_COUNT; bank_idx++)
        NNS_G2dInitImageProxy(&mgr->vram_mgrs[bank_idx]);
    return mgr;
}
