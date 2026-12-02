// FUN_02033c9c - readable. matched: src/arm9/FUN_02033c9c.c
/* Bounds-checked lookup of a 16-byte ResTexSlot by handle ID. */
#include <psz_resmgr.h>

ResTexSlot *ResMgr_GetTexSlot(ResMgr *mgr, u32 slot_id)
{
    ResTexSlot *slots = mgr->tex_slots;

    if (slots && slot_id != RESMGR_HANDLE_NONE && slot_id < mgr->tex_cap)
        return &slots[slot_id];
    return 0;
}
