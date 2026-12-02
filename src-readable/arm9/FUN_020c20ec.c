// FUN_020c20ec - readable. matched: src/arm9/FUN_020c20ec.c
/* Reset all active 2D resource slots, allocate any missing entries, and clear the VRAM pool. */
#include <psz_engine_v4.h>

void G2dResMgr_ResetActiveSlots(G2dResMgr *mgr)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < G2D_RES_SLOT_COUNT; slot_idx++) {
        G2dResSlot *entry = mgr->slots[slot_idx];

        if (!entry) {
            entry = psz_new(G2D_RES_SLOT_ALLOC_SIZE);
            if (entry)
                entry = G2dResSlot_Ctor(entry);
            mgr->slots[slot_idx] = entry;
        } else if (entry->state != G2D_RES_SLOT_INACTIVE)
            G2dResSlot_Reset(entry);
    }
    VramNodePool_ResetAll(VramNodePool_GetInstance());
}
