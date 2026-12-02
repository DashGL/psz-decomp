// FUN_020b05bc - readable. matched: src/arm9/FUN_020b05bc.c
/* Unequip the current armor and mark the requested armor bag slot equipped when valid. */
#include <psz_ui_v3.h>

s32 EquipBag_EquipArmor(EquipBagObj *bag, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < bag->capacity) {
        if (bag->slots[slot_idx].category == EQUIP_CAT_ARMOR) {
            EquipBag_UnequipArmor(bag);
            bag->equip_flags[slot_idx] |= EQUIP_FLAG_ARMOR;
            return 1;
        }
    }
    return 0;
}
