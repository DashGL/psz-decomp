// FUN_0204ea00 - readable. matched: src/arm9/FUN_0204ea00.c
/* Scan all 80 inventory slots and return the last slot index matching both key and packed attribute. */
#include <psz_stage_ext.h>

s32 Inventory_FindLastMatching(const ItemRecord16 *target_item)
{
    s32 found_slot = -1;
    s32 slot_idx;
    u8 *bag_ptr = StageExt_SaveMgrGetInstance()->inventory_bag;
    for (slot_idx = 0; slot_idx < ITEM_INVENTORY_COUNT; slot_idx++) {
        ItemRecord16 slot_rec = *StageExt_InventoryGetSlot(bag_ptr, slot_idx);
        ItemKey4 target_key;
        ItemKey4 slot_key;
        s32 is_match = 0;
        slot_key = slot_rec.key;
        target_key = target_item->key;
        if (StageExt_ItemKeyEquals(&target_key, &slot_key) &&
            ((target_item->attr_word & ITEM_PACK_ATTR_MASK) >> ITEM_PACK_ATTR_SHIFT) ==
            ((slot_rec.attr_word & ITEM_PACK_ATTR_MASK) >> ITEM_PACK_ATTR_SHIFT))
            is_match = 1;
        if (is_match)
            found_slot = slot_idx;
    }
    return found_slot;
}
