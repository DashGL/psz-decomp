// FUN_02033158 - readable. matched: src/arm9/FUN_02033158.c
/* Clear a stage trigger slot when the group ID matches and the slot index is in [0, 3]. */
#include <psz_stage_ext.h>

void StageTrigger_ClearSlot(StageTriggerEntry *trigger, u32 group_id, s32 slot_idx)
{
    if (group_id == trigger->group_id && slot_idx >= 0 && slot_idx < STAGE_TRIGGER_SLOT_LIMIT)
        trigger->slots[slot_idx] = 0;
}
