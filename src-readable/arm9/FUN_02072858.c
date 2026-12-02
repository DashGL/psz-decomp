// FUN_02072858 - readable. matched: src/arm9/FUN_02072858.c
/* Clear the collider pool busy bit and release FX handles for all active collider slots. */
#include <psz_gameplay_v3.h>

void ColliderPool_ReleaseFlagged(ColliderPool *pool)
{
    s32 slot_idx;
    pool->pool_flags &= ~COLLIDER_POOL_FLAG_BUSY;
    for (slot_idx = 0; slot_idx < pool->slot_count; slot_idx++) {
        ColliderSlot *slot = &pool->slots[slot_idx];
        if (slot->flags & COLLIDER_SLOT_FLAG_ACTIVE) {
            Gp3_FxMgrReleaseHandle(Gp3_FxMgrGetInstance(), slot->fx_handle);
            slot->fx_handle = COLLIDER_HANDLE_NONE;
        }
    }
}
