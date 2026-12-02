// FUN_020b0684 - readable. matched: src/arm9/FUN_020b0684.c
/* Unequip the currently equipped Mag slot by clearing EQUIP_FLAG_MAG. */
#include <psz_shop_ui.h>

int EquipBag_UnequipMag(EquipItemBag *bag)
{
    int slot_idx = EquipBag_FindMagSlot(bag);

    if (slot_idx >= 0 && slot_idx < bag->capacity) {
        ItemBagEntry *entries = bag->entries;
        ItemBagEntry *entry = &entries[slot_idx];

        if (entries[slot_idx].key.bytes[0] == ITEM_CAT_WEAPON_OR_MAG &&
            entry->key.bytes[1] == ITEM_SUBTYPE_MAG) {
            u32 *flags_arr = bag->equip_flags;

            if (ShopUi_HasFlagEqTrue(flags_arr[slot_idx], EQUIP_FLAG_MAG)) {
                flags_arr[slot_idx] &= ~EQUIP_FLAG_MAG;
                return 1;
            }
        }
    }
    return 0;
}
