// FUN_020b05f0 - readable. matched: src/arm9/FUN_020b05f0.c
/* Unequip the currently equipped armor slot and clear all four armor unit slots. */
#include <psz_shop_ui.h>

int EquipBag_UnequipArmor(EquipItemBag *bag)
{
    int slot_idx = EquipBag_FindArmorSlot(bag);
    u8 unit_idx;

    if (slot_idx >= 0 && slot_idx < bag->capacity &&
        bag->entries[slot_idx].key.bytes[0] == ITEM_CAT_ARMOR) {
        u32 *flags_arr = bag->equip_flags;

        if (ShopUi_HasFlagEqTrue(flags_arr[slot_idx], EQUIP_FLAG_ARMOR)) {
            flags_arr[slot_idx] &= ~EQUIP_FLAG_ARMOR;
            for (unit_idx = 0; unit_idx < EQUIP_ARMOR_UNIT_SLOTS; unit_idx++)
                EquipBag_UnequipUnitSlot(bag, unit_idx);
            return 1;
        }
    }
    return 0;
}
