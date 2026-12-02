// FUN_020b0648 - readable. matched: src/arm9/FUN_020b0648.c
/* Unequip the current Mag and mark the requested Mag bag slot equipped when valid. */
#include <psz_ui_v3.h>

s32 EquipBag_EquipMag(EquipBagObj *bag, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < bag->capacity) {
        ItemBagSlot *slot = &bag->slots[slot_idx];

        if (slot->category == EQUIP_CAT_MAG && slot->subtype == EQUIP_SUBTYPE_MAG) {
            EquipBag_UnequipMag(bag);
            bag->equip_flags[slot_idx] |= EQUIP_FLAG_MAG;
            return 1;
        }
    }
    return 0;
}
