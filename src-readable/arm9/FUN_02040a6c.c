// FUN_02040a6c - readable. matched: src/arm9/FUN_02040a6c.c
/* Allocate the stage event slot array based on the metadata count and reset every slot. */
#include <psz_stage_v4.h>

void StageEventMgr_AllocSlots(StageEventMgrV4 *mgr)
{
    s32 slot_idx;
    mgr->slot_count = mgr->meta->slot_count;
    mgr->slots = crt_new_array_v4(mgr->slot_count, STAGE_EVENT_SLOT_SIZE, 0, g_StageEventSlotCtorThumbV4, 0);
    for (slot_idx = 0; slot_idx < mgr->slot_count; slot_idx++)
        StageEventSlot_Reset(&mgr->slots[slot_idx]);
}
