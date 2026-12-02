// FUN_020727b4 - readable. matched: src/arm9/FUN_020727b4.c
/* Configure a collider slot for mode 0 with a single value and mark the slot dirty. */
#include <psz_gameplay_v3.h>

void ColliderPool_SetSlotModeZero(ColliderPool *pool, s32 slot_idx, u32 value_a)
{
    if (slot_idx >= 0 && slot_idx < pool->slot_count) {
        ColliderSlot *slot = &pool->slots[slot_idx];
        slot->mode = 0;
        slot->value_a = value_a;
        slot->flags |= COLLIDER_SLOT_FLAG_DIRTY;
    }
}
