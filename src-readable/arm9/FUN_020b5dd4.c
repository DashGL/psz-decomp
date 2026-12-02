// FUN_020b5dd4 - readable. matched: src/arm9/FUN_020b5dd4.c
/* Combine weapon, mag, armor, descriptor, and unit-slot MST contributions. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipStat_ComputeTotalMst(EquipStatObj *provider, EquipWeaponDesc *weapon_item, void *mag_item,
                              void *armor_item, EquipItemRecord *unit_slots)
{
    void *char_desc = provider->GetDescriptor();
    s32 unit_bonus = EquipUnit_AggregateEffect(provider, unit_slots, EQUIP_EFF_MST);
    s32 grind_bonus = EquipWeapon_GetGrindMstBonus(provider, weapon_item);
    s32 weapon_base = EquipStat_GetMstWeaponBase(provider, weapon_item, 0);
    s32 combo_bonus = EquipStat_GetMstComboBonus(provider, weapon_item, armor_item);
    s32 armor_bonus = EquipStat_SumArmorEffectMst(provider);
    s32 desc_bonus = EquipStat_GetMstDescBonus(provider, char_desc);
    s32 mag_bonus = EquipStat_GetMstMagBonus(provider, mag_item);

    return grind_bonus + (weapon_base + (combo_bonus + (unit_bonus + (armor_bonus + (desc_bonus + mag_bonus)))));
}

#ifdef __cplusplus
}
#endif
