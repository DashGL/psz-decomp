// FUN_0207278c - readable. matched: src/arm9/FUN_0207278c.c
/* Set a collider slot's yaw angle and mark its dirty flag when the index is in range. */
#include <psz_action_ui.h>

void ColliderPool_SetSlotYaw(ColliderPool *pool, int slot_idx, u32 yaw)
{
    if (slot_idx >= 0 && slot_idx < pool->slot_count) {
        ColliderSlot *entry = &pool->slots[slot_idx];

        entry->yaw = yaw;
        entry->flags |= COLLIDER_FLAG_DIRTY;
    }
}
