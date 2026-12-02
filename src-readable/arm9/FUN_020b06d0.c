// FUN_020b06d0 - readable. matched: src/arm9/FUN_020b06d0.c
/* Equip a category-2 unit slot for a player index after unequipping any previous unit. */
#include <psz_ui_v2.h>

s32 EquipBag_AssignPlayerSlot(EquipBag *bag, s32 slot_idx, u32 player_slot)
{
    if (slot_idx >= 0 && slot_idx < bag->active_count &&
        bag->slots[slot_idx].category == EQUIP_BAG_UNIT_CATEGORY) {
        u32 *slot_flags;

        EquipBag_UnequipUnitSlot(bag, player_slot);
        slot_flags = &bag->equip_flags[slot_idx];
        if (player_slot < EQUIP_BAG_PLAYER_COUNT)
            *slot_flags |= 1u << (player_slot + EQUIP_BAG_PLAYER_BIT_SHIFT);
        return 1;
    }
    return 0;
}
