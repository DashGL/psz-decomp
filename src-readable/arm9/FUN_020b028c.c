// FUN_020b028c - readable. matched: src/arm9/FUN_020b028c.c
/* Insert an item into a free bag slot or merge its stack count into an existing matching slot. */
#include <psz_ui_v7.h>

s32 BagInventory_InsertItem(BagInventoryRaw *bag, void *item_src, u32 find_option)
{
    s32 target_slot = BagInventory_FindSlot(bag, item_src, find_option);

    if (target_slot != NPC_ACTION_NONE) {
        s32 byte_off = target_slot * BAG_RECORD_STRIDE;
        if (ItemDescPanel_IsHidden(UIV7_AS_PTR(void, bag->records_addr + byte_off)))
            BagItem_Copy(UIV7_AS_PTR(void, bag->records_addr + byte_off), item_src);
        else {
            s32 add_qty = BagItem_GetCount(item_src);
            u32 rec_base = bag->records_addr;
            s32 cur_qty = BagItem_GetCount(UIV7_AS_PTR(void, rec_base + byte_off));
            BagItem_SetCount(UIV7_AS_PTR(void, rec_base + byte_off), add_qty + cur_qty);
        }
    }
    return target_slot;
}
