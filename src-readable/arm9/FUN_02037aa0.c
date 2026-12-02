// FUN_02037aa0 - readable. matched: src/arm9/FUN_02037aa0.c
/* Unregister every texture slot in ResMgr from 0 up to tex_cap - 1. */
#include <psz_resmgr.h>

int ResMgr_UnregisterAllTex(ResMgr *mgr)
{
    int slot_idx = 0;

    while (slot_idx < mgr->tex_cap) {
        ResMgr_UnregisterTex(mgr, slot_idx);
        slot_idx++;
    }
    return 0;
}
