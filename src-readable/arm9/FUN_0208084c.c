// FUN_0208084c - readable. matched: src/arm9/FUN_0208084c.c
/* Deactivate and release all four 28-byte actor effect slots and return the table pointer. */
#include <psz_gameplay_v2.h>

ActorFxSlot *ActorFxTable_ResetAll(ActorFxSlot *slots)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < ACTOR_FX_SLOT_COUNT; slot_idx++) {
        ActorFxSlot *cur_slot = &slots[slot_idx];
        cur_slot->active = 0;
        ActorFxSlot_Release(cur_slot);
    }
    return slots;
}
