// FUN_02042790 - readable. matched: src/arm9/FUN_02042790.c
/* Clear all eight event slots on mgr. */
#include <psz_model3d.h>

void StageEventMgr_ClearSlots(StageEventMgr *mgr)
{
    u32 slot_idx;

    for (slot_idx = 0; slot_idx < STAGE_EVENT_SLOT_COUNT; slot_idx++)
        mgr->slots[slot_idx] = 0;
}
