// FUN_020b03bc - readable. matched: src/arm9/FUN_020b03bc.c
/* Equip or select slot_idx unless check_equipped is set and the global slot is occupied. */
#include <psz_shop_ui.h>

int ItemBag_TryEquipSlot(void *target, int slot_idx, int check_equipped, int equip_arg)
{
    if (check_equipped) {
        EquipItemBag *bag = EquipBag_GetGlobal();
        int occupied;

        if (slot_idx >= 0 && slot_idx < bag->capacity)
            occupied = ShopUi_BoolEnum(bag->equip_flags[slot_idx] != 0);
        else
            occupied = 0;
        if (occupied)
            return EQUIP_SLOT_NONE;
    }
    return ItemBag_EquipAt(target, slot_idx, equip_arg) != EQUIP_SLOT_NONE;
}
