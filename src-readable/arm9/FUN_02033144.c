// FUN_02033144 - readable. matched: src/arm9/FUN_02033144.c
/* Evaluate the stage event slot condition and mark the slot triggered on match. */
#include <psz_stage_v2.h>

void StageEventSlot_CheckCondition(StageEventSlotV2 *slot, void *desc)
{
    if (StageCond_CheckSlot(slot->cond_state, desc))
        slot->triggered = 1;
}
