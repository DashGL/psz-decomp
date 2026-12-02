// FUN_020b08e4 - readable. matched: src/arm9/FUN_020b08e4.c
/* Find the first unit-category bag slot currently equipped in the requested player slot. */
#include <psz_ui_v3.h>

s32 EquipBag_FindEquippedUnit(EquipBagObj *bag, u32 player_slot)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < bag->capacity; slot_idx++)
        if (bag->slots[slot_idx].category == EQUIP_CAT_UNIT && EquipFlags_IsPlayerEquipped(&bag->equip_flags[slot_idx], player_slot))
            return slot_idx;
    return ITEM_BAG_SLOT_INVALID;
}
