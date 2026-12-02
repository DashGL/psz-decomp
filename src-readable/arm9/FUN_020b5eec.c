// FUN_020b5eec - readable. matched: src/arm9/FUN_020b5eec.c
/* Combine six ordered descriptor and equipment ATA contributions. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipStat_ComputeTotalAta(EquipStatObj *provider, void *weapon_item, void *mag_item,
                              void *armor_item, void *unit_slots)
{
    void *char_desc = provider->GetDescriptor();
    s32 armor_bonus = EquipStat_GetAtaArmorBonus(provider, armor_item);
    s32 combo_bonus = EquipStat_GetAtaComboBonus(provider, weapon_item, armor_item);
    s32 unit_bonus = EquipStat_GetAtaUnitBonus(provider, unit_slots);
    s32 weapon_bonus = EquipStat_GetAtaWeaponBonus(provider, weapon_item);
    s32 desc_bonus = EquipStat_GetAtaDescBonus(provider, char_desc);
    s32 mag_bonus = EquipStat_GetAtaMagBonus(provider, mag_item);

    return armor_bonus + (combo_bonus + (unit_bonus + (weapon_bonus + (desc_bonus + mag_bonus))));
}

#ifdef __cplusplus
}
#endif
