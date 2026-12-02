// FUN_0208b94c - readable. matched: src/arm9/FUN_0208b94c.c
/* Check whether the specified inventory item ID is currently equipped as weapon, armor, mag, or unit. */
#include <psz_ui_v4.h>

s32 ItemEquip_IsItemEquipped(void *ctx, s32 item_id)
{
    s32 unit_idx;

    if (item_id == EquipSlot_GetWeaponId(GameProfile_GetInstance())
        || item_id == EquipSlot_GetArmorId(GameProfile_GetInstance())
        || item_id == EquipSlot_GetMagId(GameProfile_GetInstance()))
        return 1;
    for (unit_idx = 0; unit_idx < ITEM_EQUIP_UNIT_SLOT_COUNT; unit_idx++)
        if (item_id == EquipSlot_GetUnitId(GameProfile_GetInstance(), unit_idx))
            return 1;
    return 0;
}
