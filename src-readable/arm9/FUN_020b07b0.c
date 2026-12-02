// FUN_020b07b0 - readable. matched: src/arm9/FUN_020b07b0.c
/* Return the equipped weapon entry from bag, or a cleared fallback g_EmptyEquipItem. */
#include <psz_shop_ui.h>

ItemBagEntry *EquipBag_GetWeaponItem(const EquipItemBag *bag)
{
    int cap;
    int slot_idx;

    for (slot_idx = 0, cap = bag->capacity; slot_idx < cap; slot_idx++) {
        if (ShopUi_HasFlagEnum(bag->equip_flags[slot_idx], EQUIP_FLAG_WEAPON))
            return &bag->entries[slot_idx];
    }
    EquipItem_Clear(&g_EmptyEquipItem);
    return &g_EmptyEquipItem;
}
