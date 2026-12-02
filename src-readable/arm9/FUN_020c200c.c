// FUN_020c200c - readable. matched: src/arm9/FUN_020c200c.c
/* Allocate or reset all 8 resource slots in the 2D resource manager and clear bank flags. */
#include <psz_engine_v4.h>

void G2dResMgr_InitSlots(G2dResMgr *mgr)
{
    s32 slot_idx;
    G2dResSlot *entry;

    if (!mgr->slots) {
        mgr->slots = psz_new_aligned(G2D_RES_TABLE_BYTES, HEAP_DEFAULT_ALIGN);
        for (slot_idx = 0; slot_idx < G2D_RES_SLOT_COUNT; ++slot_idx) {
            entry = psz_new(G2D_RES_SLOT_ALLOC_SIZE);
            if (entry)
                entry = G2dResSlot_Ctor(entry);
            mgr->slots[slot_idx] = entry;
        }
    } else {
        for (slot_idx = 0; slot_idx < G2D_RES_SLOT_COUNT; ++slot_idx) {
            entry = mgr->slots[slot_idx];
            if (!entry) {
                entry = psz_new(G2D_RES_SLOT_ALLOC_SIZE);
                if (entry)
                    entry = G2dResSlot_Ctor(entry);
                mgr->slots[slot_idx] = entry;
            } else
                G2dResSlot_Reset(entry);
        }
    }
    for (slot_idx = 0; slot_idx < G2D_RES_BANK_COUNT; ++slot_idx)
        mgr->bank_flags[slot_idx] = 0;
}
