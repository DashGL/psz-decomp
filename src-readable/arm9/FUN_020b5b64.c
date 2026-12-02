// FUN_020b5b64 - readable. matched: src/arm9/FUN_020b5b64.c
/* Compute total ATP when previewing an equipped item or unit-slot replacement. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipStat_PreviewAtpWithItem(EquipStatObj *provider, EquipWeaponDesc *preview_item, s32 unit_slot)
{
    EquipItemRecord unit_buf[EQUIP_UNIT_SLOT_COUNT];
    EquipWeaponDesc weapon_buf;
    EquipItemRecord mag_buf, armor_buf;

    provider->GetWeapon(&weapon_buf);
    provider->GetMag(&mag_buf);
    provider->GetArmor(&armor_buf);
    EquipUnit_CollectAllSlots(provider, unit_buf);
    if (EquipItem_HasCategory(preview_item, EQUIP_CAT_UNIT) || unit_slot != EQUIP_UNIT_SLOT_NONE) {
        if (unit_slot < 0 || unit_slot >= EQUIP_UNIT_EDIT_LIMIT)
            unit_slot = EQUIP_UNIT_EDIT_LIMIT;
        EquipItem_CopyDesc(&unit_buf[unit_slot], preview_item);
        return EquipStat_ComputeTotalAtp(provider, &weapon_buf, &mag_buf, &armor_buf, unit_buf);
    }
    return EquipStat_ComputeTotalAtp(provider, preview_item, &mag_buf, &armor_buf, unit_buf);
}

#ifdef __cplusplus
}
#endif
