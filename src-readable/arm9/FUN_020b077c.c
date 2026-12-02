// FUN_020b077c - readable. matched: src/arm9/FUN_020b077c.c
/* Find the index of the equipped weapon slot in bag, or -1 if none is equipped. */
#include <psz_shop_ui.h>

#ifdef __cplusplus
extern "C" {
#endif

int EquipBag_FindWeaponSlot(const EquipItemBag *bag)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < bag->capacity; slot_idx++) {
        int matched = ShopUi_BoolInt(bag->equip_flags[slot_idx] & EQUIP_FLAG_WEAPON);

        if (matched)
            return slot_idx;
    }
    return EQUIP_SLOT_NONE;
}

#ifdef __cplusplus
}
#endif
