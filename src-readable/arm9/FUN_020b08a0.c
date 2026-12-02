// FUN_020b08a0 - readable. matched: src/arm9/FUN_020b08a0.c
/* Return the equipped Mag entry from bag, or a cleared fallback g_EmptyEquipItem. */
#include <psz_shop_ui.h>

#ifdef __cplusplus
extern "C" {
#endif

ItemBagEntry *EquipBag_GetMagItem(const EquipItemBag *bag)
{
    int slot_idx = 0;

    for (; slot_idx < bag->capacity; slot_idx++) {
        int matched = ShopUi_BoolInt((bag->equip_flags[slot_idx] & EQUIP_FLAG_MAG) != 0);

        if (matched)
            return &bag->entries[slot_idx];
    }
    EquipItem_Clear(&g_EmptyEquipItem);
    return &g_EmptyEquipItem;
}

#ifdef __cplusplus
}
#endif
