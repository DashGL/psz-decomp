// FUN_0203526c - readable. matched: src/arm9/FUN_0203526c.c
/* Store an actor pointer into the party actor table when the slot index is valid. */
#include <psz_stage_ext.h>

s32 PartyActorMgr_SetSlot(void **actor_slots, s32 slot_idx, void *actor_ptr)
{
    if (StageExt_PartySlotIsValid(slot_idx)) {
        actor_slots[slot_idx] = actor_ptr;
        return 1;
    }
    return 0;
}
