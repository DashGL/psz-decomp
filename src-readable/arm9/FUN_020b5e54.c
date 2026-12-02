// FUN_020b5e54 - readable. matched: src/arm9/FUN_020b5e54.c
/* Compute total ATA when previewing a unit, weapon, or armor replacement. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void EquipStat_PreviewAtaWithItem(EquipStatObj *provider, void *preview_item, s32 unit_slot)
{
    EquipItemRecord unit_slots[EQUIP_UNIT_SLOT_COUNT];
    EquipItemRecord weapon_item, armor_item, mag_item;

    provider->GetWeapon(&weapon_item);
    provider->GetArmor(&armor_item);
    provider->GetMag(&mag_item);
    EquipUnit_CollectAllSlots(provider, unit_slots);
    if (EquipItem_HasCategory(preview_item, EQUIP_CAT_UNIT) || unit_slot != EQUIP_UNIT_SLOT_NONE) {
        if (unit_slot < 0 || unit_slot >= EQUIP_UNIT_EDIT_LIMIT)
            unit_slot = EQUIP_UNIT_EDIT_LIMIT;
        EquipItem_CopyDesc(&unit_slots[unit_slot], preview_item);
        EquipStat_ComputeTotalAta(provider, &weapon_item, &mag_item, &armor_item, unit_slots);
    } else if (EquipItem_HasCategory(preview_item, EQUIP_CAT_WEAPON))
        EquipStat_ComputeTotalAta(provider, preview_item, &mag_item, &armor_item, unit_slots);
    else
        EquipStat_ComputeTotalAta(provider, &weapon_item, &mag_item, preview_item, unit_slots);
}

#ifdef __cplusplus
}
#endif
