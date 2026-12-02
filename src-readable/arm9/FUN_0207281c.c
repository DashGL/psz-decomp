// FUN_0207281c - readable. matched: src/arm9/FUN_0207281c.c
/* Return a collider slot's state byte if the index is valid and the slot is active. */
#include <psz_action_ui.h>

int ColliderPool_GetSlotState(ColliderPool *pool, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < pool->slot_count) {
        ColliderSlot *entry = &pool->slots[slot_idx];

        if (entry->flags & COLLIDER_FLAG_ACTIVE)
            return entry->state_byte;
    }
    return 0;
}
