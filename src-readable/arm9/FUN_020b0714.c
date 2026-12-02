// FUN_020b0714 - readable. matched: src/arm9/FUN_020b0714.c
/* Locate an equipped unit slot (kind 2), verify its predicate, and clear bit (slot_key + 3) in its flags. */
#include <psz_ui_v6.h>

s32 ItemBag_ClearUnitEquipBit(ItemEquipBagObj *bag, u32 unit_slot_key)
{
    s32 found_idx = UiV6_GetEquippedUnitSlot(bag, unit_slot_key);

    if (found_idx >= 0 && found_idx < bag->capacity &&
        bag->slots[found_idx].key.bytes[0] == ITEM_BAG_UNIT_KIND) {
        if (UiV6_ItemEquipCheckBit(&bag->slot_flags[found_idx], unit_slot_key) == 1) {
            u32 *flags_base = bag->slot_flags;
            if (unit_slot_key < ITEM_BAG_UNIT_KEY_LIMIT)
                flags_base[found_idx] &= ~(1u << (unit_slot_key + ITEM_BAG_UNIT_BIT_SHIFT));
            return 1;
        }
    }
    return 0;
}
