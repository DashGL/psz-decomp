// FUN_0204bb2c - readable. matched: src/arm9/FUN_0204bb2c.c
/* Decrement counters on up to five unmasked entity animation slots when their delay reaches zero. */
#include <psz_game_v6.h>

void EntitySlots_TickCounters(G6EntityTickObj *entity)
{
    s32 slot_idx;
    void *slot_base;
    void *slot_handle;

    if (!(entity->tick_flags & G6_ENTITY_TICK_ENABLE_BIT))
        return;
    if (entity->tick_mode > 1u)
        return;
    slot_base = entity->slot_base;
    if (!slot_base)
        return;
    for (slot_idx = 0; slot_idx < G6_ENTITY_SLOT_COUNT; slot_idx++) {
        if (G6_VOL_LOAD_U32(entity->tick_flags) & (1u << (slot_idx + G6_ENTITY_SLOT_SKIP_BASE_BIT)))
            continue;
        slot_handle = EntitySlot_Resolve(slot_base, slot_idx);
        if (!slot_handle)
            continue;
        if (EntitySlot_GetDelay(slot_handle) > 0)
            continue;
        EntitySlot_SetCounter(slot_handle, EntitySlot_GetCounter(slot_handle) - 1);
    }
}
