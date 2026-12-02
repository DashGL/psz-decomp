// FUN_020b091c - readable. matched: src/arm9/FUN_020b091c.c
/* Return the equipped unit slot for a player index, or clear and return the global empty fallback. */
#include <psz_ui_v3.h>

ItemBagSlot *EquipBag_GetEquippedUnitOrEmpty(EquipBagObj *bag, u32 player_slot)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < bag->capacity; slot_idx++)
        if (bag->slots[slot_idx].category == EQUIP_CAT_UNIT && EquipFlags_IsPlayerEquipped(&bag->equip_flags[slot_idx], player_slot))
            return &bag->slots[slot_idx];
    BattleItemEntry_Clear(g_EmptyEquipItem);
    return g_EmptyEquipItem;
}
