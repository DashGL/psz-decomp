// FUN_020b00e8 - readable. matched: src/arm9/FUN_020b00e8.c
/* Compute how many units of a stackable item can be added into an existing or new bag inventory slot. */
#include <psz_ui_v7.h>

s32 BagInventory_CalcAddRoom(BagInventory *bag, BagItemKey4 *item_src, s32 allow_unlimited, s32 *out_needs_new)
{
    BagItemKey4 key_hdr = *item_src;
    BagItemInfo *item_meta = BagItem_LookupInfo(&key_hdr);
    s32 max_stack;
    s32 idx;
    s32 avail_space;

    if (out_needs_new)
        *out_needs_new = 0;
    if (!item_meta)
        return NPC_ACTION_NONE;
    max_stack = item_meta->stack_limit;
    if (!max_stack)
        max_stack = BAG_STACK_DEFAULT_MAX;
    if (!UIV7_ENUM_BOOL(max_stack > 1))
        return NPC_ACTION_NONE;
    for (idx = 0; idx < bag->slot_count; ++idx) {
        BagItemKey4 slot_key = *UIV7_AS_PTR(BagItemKey4, bag->records + BAG_RECORD_STRIDE * idx);
        s32 can_merge = !BagItem_IsSlotEmpty(&slot_key);
        if (can_merge) {
            BagItemKey4 req_key;
            BagItemKey4 cmp_key = *UIV7_AS_PTR(BagItemKey4, bag->records + BAG_RECORD_STRIDE * idx);
            req_key = *item_src;
            can_merge = UIV7_IS_NONZERO(BagItem_SameStackKey(&cmp_key, &req_key));
        }
        if (can_merge) {
            if (allow_unlimited)
                avail_space = BAG_STACK_UNLIMITED_MAX;
            else {
                BagItemKey4 exist_key = *item_src;
                avail_space = BagItem_GetMaxStack(&exist_key);
            }
            avail_space -= BagItem_GetCount(bag->records + BAG_RECORD_STRIDE * idx);
            if (avail_space - BagItem_GetCount(item_src) >= 0)
                return BagItem_GetCount(item_src);
            return avail_space;
        }
    }
    if (out_needs_new)
        *out_needs_new = 1;
    if (allow_unlimited)
        avail_space = BAG_STACK_UNLIMITED_MAX;
    else {
        BagItemKey4 new_key = *item_src;
        avail_space = BagItem_GetMaxStack(&new_key);
    }
    if (avail_space - BagItem_GetCount(item_src) >= 0)
        return BagItem_GetCount(item_src);
    return avail_space;
}
