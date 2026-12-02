// FUN_02033cbc - readable. matched: src/arm9/FUN_02033cbc.c
/* Bounds-checked lookup of a 20-byte ResAnimSlot by handle ID. */
#include <psz_resmgr.h>

ResAnimSlot *ResMgr_GetAnimSlot(ResMgr *mgr, u32 slot_id)
{
    ResAnimSlot *slots = mgr->anim_slots;

    if (slots && slot_id != RESMGR_HANDLE_NONE && slot_id < mgr->anim_cap)
        return &slots[slot_id];
    return 0;
}
