// FUN_020b7224 - readable. matched: src/arm9/FUN_020b7224.c
/* Sum weapon and five unit-slot contributions for equipment effect 45. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipStat_SumWeaponAndUnitEffect45(EquipStatObj *provider)
{
    EquipItemRecord weapon_rec;
    EquipConvertedItem converted;
    EquipItemRecord unit_slots[EQUIP_UNIT_SLOT_COUNT];
    s32 bonus_sum = 0;
    s32 eff_idx;

    provider->GetWeapon(&weapon_rec);
    if (!EquipItem_IsEmpty(&weapon_rec)) {
        EquipItemKey weapon_key = weapon_rec.key;

        if (ItemDb_ConvertItem(provider->item_db_handle, &weapon_key, &converted)) {
            for (eff_idx = 0; eff_idx < EQUIP_WEAPON_EFFECT_COUNT; eff_idx++) {
                if (EquipWeapon_GetEffectId(&converted, eff_idx) == EQUIP_EFF_WEAPON_UNIT_45)
                    bonus_sum += ItemEffect_ScaleValue(
                        EquipWeapon_GetEffectId(&converted, eff_idx),
                        converted.slot_values[eff_idx]);
            }
        }
    }
    EquipUnit_CollectAllSlots(provider, unit_slots);
    return bonus_sum + EquipUnit_AggregateEffect(provider, unit_slots, EQUIP_EFF_WEAPON_UNIT_45);
}

#ifdef __cplusplus
}
#endif
