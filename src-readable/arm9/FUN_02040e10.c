// FUN_02040e10 - readable. matched: src/arm9/FUN_02040e10.c
/* Advance both step phases for each active stage event slot and latch its current timestamps. */
#include <psz_stage_v4.h>

void StageEventMgr_UpdateSlots(StageEventMgrV4 *mgr)
{
    StageEventSlotV4 *slot = mgr->slots;
    s32 idx;
    for (idx = 0; idx < mgr->slot_count; idx++, slot++) {
        if (slot->sequence)
            StageEventSlot_StepAV4(mgr, slot->sequence, slot);
        if (slot->sequence)
            StageEventSlot_StepBV4(mgr, slot->sequence, slot);
        slot->prev_time_a = slot->cur_time_a;
        slot->prev_time_b = slot->cur_time_b;
    }
}
