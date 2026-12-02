// FUN_020b5be4 - readable. matched: src/arm9/FUN_020b5be4.c
/* Combine weapon, mag, armor, descriptor, and unit-slot ATP contributions. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipStat_ComputeTotalAtp(EquipStatObj *provider, EquipWeaponDesc *weapon_item, void *mag_item,
                              void *armor_item, EquipItemRecord *unit_slots)
{
    void *char_desc = provider->GetDescriptor();
    s32 unit_bonus = EquipUnit_AggregateEffect(provider, unit_slots, EQUIP_EFF_ATP);
    s32 grind_bonus = EquipWeapon_GetGrindAtpBonus(provider, weapon_item);
    s32 weapon_base = EquipStat_GetAtpWeaponBase(provider, weapon_item, 0);
    s32 combo_bonus = EquipStat_GetAtpComboBonus(provider, weapon_item, armor_item);
    s32 armor_bonus = EquipStat_SumArmorEffectAtp(provider);
    s32 desc_bonus = EquipStat_GetAtpDescBonus(provider, char_desc);
    s32 mag_bonus = EquipStat_GetAtpMagBonus(provider, mag_item);

    return grind_bonus + (weapon_base + (combo_bonus + (unit_bonus + (armor_bonus + (desc_bonus + mag_bonus)))));
}

#ifdef __cplusplus
}
#endif
