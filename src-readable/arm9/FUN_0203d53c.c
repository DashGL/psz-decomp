// FUN_0203d53c - readable. matched: src/arm9/FUN_0203d53c.c
/* Dispatch the stage action for an active actor panel slot when its active state flag bit 1 is set. */
#include <psz_stage_v4.h>

s32 ActorPanel_TriggerActiveTarget(void *query_arg)
{
    ActorPanelSlotV4 *slot = ActorPanel_QueryActiveSlot3V4(query_arg);
    if (slot && (slot->state_flags & BATTLE_ACTOR_FLAG_ACTIVE)) {
        StageDispatch_InvokeByIdV4(slot->target_id);
        return 1;
    }
    return 0;
}
