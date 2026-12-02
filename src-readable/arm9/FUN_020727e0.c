// FUN_020727e0 - readable. matched: src/arm9/FUN_020727e0.c
/* Configure a collider slot for mode 1 with three parameters and mark the slot dirty. */
#include <psz_gameplay_v3.h>

void ColliderPool_SetSlotModeOne(ColliderPool *pool, s32 slot_idx, u32 value_a, u32 value_b, u16 value_c)
{
    if (slot_idx >= 0 && slot_idx < pool->slot_count) {
        ColliderSlot *slot = &pool->slots[slot_idx];
        slot->mode = 1;
        slot->value_a = value_a;
        slot->value_b = value_b;
        slot->value_c = value_c;
        slot->flags |= COLLIDER_SLOT_FLAG_DIRTY;
    }
}
