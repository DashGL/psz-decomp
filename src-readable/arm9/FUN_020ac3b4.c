// FUN_020ac3b4 - readable. matched: src/arm9/FUN_020ac3b4.c
/* Return the actor panel slot value for a bounded index in 0..3, or 0 if out of range. */
#include <psz_ui_v2.h>

u32 ActorPanel_GetSlotValue(ActorCombatStats *actor, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < ACTOR_PANEL_SLOT_COUNT)
        return actor->panel_slots[slot_idx];
    return 0;
}
