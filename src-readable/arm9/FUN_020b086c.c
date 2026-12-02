// FUN_020b086c - readable. matched: src/arm9/FUN_020b086c.c
/* Find the index of the equipped Mag slot in bag, or -1 if none is equipped. */
#include <psz_shop_ui.h>

#ifdef __cplusplus
extern "C" {
#endif

int EquipBag_FindMagSlot(const EquipItemBag *bag)
{
    int slot_idx = 0;

    for (; slot_idx < bag->capacity; slot_idx++) {
        int matched = ShopUi_BoolInt((bag->equip_flags[slot_idx] & EQUIP_FLAG_MAG) != 0);

        if (matched)
            return slot_idx;
    }
    return EQUIP_SLOT_NONE;
}

#ifdef __cplusplus
}
#endif
