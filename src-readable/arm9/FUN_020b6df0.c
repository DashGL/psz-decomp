// FUN_020b6df0 - readable. matched: src/arm9/FUN_020b6df0.c
/* Collect all five unit slots and aggregate their effect 40 contribution. */
#include <psz_engine_v5.h>

u32 EquipUnit_SumEffect40(void *provider)
{
    EquipItemRecord unit_slots[EQUIP_UNIT_SLOT_COUNT];

    EquipUnit_CollectAllSlots(provider, unit_slots);
    return EquipUnit_AggregateEffect(provider, unit_slots, EQUIP_EFF_SPECIAL_40);
}
