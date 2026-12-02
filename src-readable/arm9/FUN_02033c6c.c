// FUN_02033c6c - readable. matched: src/arm9/FUN_02033c6c.c
/* Look up an occupied ResModelSlot by handle ID, returning 0 if invalid or empty. */
#include <psz_resmgr.h>

#ifdef __cplusplus
extern "C" {
#endif

ResModelSlot *ResMgr_GetModelSlot(ResMgr *mgr, u32 slot_id)
{
    ResModelSlot *slots = mgr->model_slots;

    if (slots && slot_id != RESMGR_HANDLE_NONE && slot_id < mgr->model_cap) {
        ResModelSlot *entry = &slots[slot_id];
        int occupied = ResModelSlot_IsOccupiedC(entry);

        if (occupied)
            return entry;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
