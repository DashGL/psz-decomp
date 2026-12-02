// FUN_020723bc - readable. matched: src/arm9/FUN_020723bc.c
/* Allocate five 52-byte collider slots for the pool and initialize each slot. */
#include <psz_gameplay_v3.h>

void ColliderPool_AllocSlots(ColliderPool *pool)
{
    s32 slot_idx;
    pool->slot_count = COLLIDER_POOL_SLOT_COUNT;
    pool->slots = Gp3_AllocRaw(sizeof(ColliderSlot) * pool->slot_count);
    for (slot_idx = 0; slot_idx < pool->slot_count; slot_idx++)
        Gp3_ColliderSlotReset(&pool->slots[slot_idx]);
}
