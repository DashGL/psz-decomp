// FUN_02072430 - readable. matched: src/arm9/FUN_02072430.c
/* Release every collider slot's FX handle through the FX manager and free the slot array. */
#include <psz_gameplay_v3.h>

void ColliderPool_FreeSlots(ColliderPool *pool)
{
    if (pool->slots) {
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < pool->slot_count; slot_idx++)
            Gp3_FxMgrReleaseHandle(Gp3_FxMgrGetInstance(), pool->slots[slot_idx].fx_handle);
        Gp3_FreeRaw(pool->slots);
        pool->slots = 0;
    }
}
