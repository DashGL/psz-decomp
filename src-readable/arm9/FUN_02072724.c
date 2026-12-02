// FUN_02072724 - readable. matched: src/arm9/FUN_02072724.c
/* Release the active collider handle for a valid slot index and reset that slot. */
#include <psz_action_ui.h>

void ColliderPool_ReleaseSlot(ColliderPool *pool, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < pool->slot_count) {
        ColliderSlot *entry = &pool->slots[slot_idx];

        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), entry->collider_handle);
        ColliderSlot_Reset(entry);
    }
}
