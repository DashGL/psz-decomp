// FUN_020b6e0c - readable. matched: src/arm9/FUN_020b6e0c.c
/* Collect five unit slots and aggregate an effect ID when it lies in the 41..43 range. */
#include <psz_engine_v5.h>

s32 EquipUnit_SumEffectRange(void *provider, u32 effect_id)
{
    EquipItemRecord unit_slots[EQUIP_UNIT_SLOT_COUNT];

    if (effect_id - EQUIP_EFF_RANGE_MIN <= EQUIP_EFF_RANGE_SPAN) {
        EquipUnit_CollectAllSlots(provider, unit_slots);
        return EquipUnit_AggregateEffect(provider, unit_slots, effect_id);
    }
    return 0;
}
