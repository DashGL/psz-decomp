// FUN_02072760 - readable. matched: src/arm9/FUN_02072760.c
/* Update a collider slot's primary parameter pair and mark the slot dirty. */
#include <psz_gameplay_v3.h>

void ColliderPool_SetSlotParams(ColliderPool *pool, s32 slot_idx, u32 param_a, u32 param_b)
{
    if (slot_idx >= 0 && slot_idx < pool->slot_count) {
        ColliderSlot *slot = &pool->slots[slot_idx];
        slot->param_a = param_a;
        slot->param_b = param_b;
        slot->flags |= COLLIDER_SLOT_FLAG_DIRTY;
    }
}
