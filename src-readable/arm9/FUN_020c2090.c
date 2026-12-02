// FUN_020c2090 - readable. matched: src/arm9/FUN_020c2090.c
/* Destroy all eight 2D resource slots, free the slot table, and delete the global manager state. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void G2dResMgr_Cleanup(G2dResMgrCpp *mgr)
{
    for (s32 slot_idx = 0; slot_idx < G2D_RES_SLOT_COUNT; slot_idx++) {
        if (mgr->slots[slot_idx]) {
            if (mgr->slots[slot_idx]) {
                delete mgr->slots[slot_idx];
                mgr->slots[slot_idx] = 0;
            }
            mgr->slots[slot_idx] = 0;
        }
    }
    if (mgr->slots) {
        psz_delete_array(mgr->slots);
        mgr->slots = 0;
    }
    if (g_G2dResMgrState) {
        delete g_G2dResMgrState;
        g_G2dResMgrState = 0;
    }
}

#ifdef __cplusplus
}
#endif
