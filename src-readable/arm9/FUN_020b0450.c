// FUN_020b0450 - readable. matched: src/arm9/FUN_020b0450.c
/* Find a matching inventory item and either clear the slot or subtract the requested stack count. */
#include <psz_ui_v3.h>

s32 ItemBag_ConsumeMatching(ItemBagObj *bag, s32 item_id, s32 amount)
{
    s32 slot_idx = ItemBag_FindMatchingSlot(bag, item_id, amount);

    if (slot_idx != ITEM_BAG_SLOT_INVALID) {
        ItemBagSlot *slot = &bag->slots[slot_idx];

        if (amount < 0 || amount == SaveItem_GetStackCount(slot))
            BattleItemEntry_Clear(slot);
        else
            SaveItem_SetStackCount(slot, SaveItem_GetStackCount(slot) - amount);
        return 1;
    }
    return 0;
}
