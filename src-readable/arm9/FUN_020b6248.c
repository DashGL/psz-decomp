// FUN_020b6248 - readable. matched: src/arm9/FUN_020b6248.c
/* Collect all five unit slots and aggregate their ATP contribution. */
#include <psz_engine_v5.h>

u32 EquipUnit_SumEffectAtp(void *provider)
{
    EquipItemRecord unit_slots[EQUIP_UNIT_SLOT_COUNT];

    EquipUnit_CollectAllSlots(provider, unit_slots);
    return EquipUnit_AggregateEffect(provider, unit_slots, EQUIP_EFF_ATP);
}
