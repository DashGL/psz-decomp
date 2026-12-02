// FUN_020b057c - readable. matched: src/arm9/FUN_020b057c.c
/* Unequip the currently equipped weapon slot by clearing EQUIP_FLAG_WEAPON. */
#include <psz_shop_ui.h>

int EquipBag_UnequipWeapon(EquipItemBag *bag)
{
    int slot_idx = EquipBag_FindWeaponSlot(bag);

    if (slot_idx >= 0 && slot_idx < bag->capacity) {
        ItemBagEntry *entries = bag->entries;

        if (entries[slot_idx].key.bytes[0] == ITEM_CAT_WEAPON_OR_MAG) {
            u32 *flags_arr = bag->equip_flags;

            if (ShopUi_HasFlagEqTrue(flags_arr[slot_idx], EQUIP_FLAG_WEAPON)) {
                flags_arr[slot_idx] &= ~EQUIP_FLAG_WEAPON;
                return 1;
            }
        }
    }
    return 0;
}
