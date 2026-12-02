// FUN_02030738 - readable. matched: src/arm9/FUN_02030738.c
/* Return 1 if any of the four trigger slots holds an active (non -1) ID, else 0. */
#include <psz_stage_col.h>

int StageObjTrigger_HasActiveSlot(StageObjTrigger *trigger)
{
    s16 *slot_arr = trigger->slots;
    int slot_idx;
    for (slot_idx = 0; slot_idx < STAGE_TRIGGER_SLOT_COUNT; slot_idx++)
        if (slot_arr[slot_idx] != STAGE_TRIGGER_SLOT_EMPTY)
            return 1;
    return 0;
}
