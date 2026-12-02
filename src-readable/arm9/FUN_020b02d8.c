// FUN_020b02d8 - readable. matched: src/arm9/FUN_020b02d8.c
/* Locate a stackable slot (up to 999 when expanded) or the first empty slot in an item bag. */
#include <psz_ui_v6.h>

s32 ItemBag_FindStackOrEmptySlot(ItemBagCtrlObj *bag, ItemBagSlot *item, s32 expanded_cap)
{
    ItemCodeKey item_key = item->key;
    ItemCodeKey cand_key;
    ItemCodeKey empty_key;
    s32 slot_idx;

    if (UiV6_ItemKeyIsEmpty(&item_key))
        return -1;
    if (UiV6_ItemIsStackable(&item_key)) {
        s32 qty = UiV6_ItemGetQuantity(item);
        if (UiV6_ItemGetMaxStack(&item_key) < qty)
            return -1;
        for (slot_idx = 0; slot_idx < bag->capacity; slot_idx++) {
            cand_key = bag->slots[slot_idx].key;
            if (UiV6_ItemKeysEqual(&cand_key, &item_key)) {
                if (UiV6_ItemSlotCanAddQty(&bag->slots[slot_idx], qty, expanded_cap ? ITEM_BAG_EXPANDED_MAX_STACK : -1))
                    return slot_idx;
                return -1;
            }
        }
    }
    for (slot_idx = 0; slot_idx < bag->capacity; slot_idx++) {
        empty_key = bag->slots[slot_idx].key;
        if (UiV6_ItemKeyIsEmpty(&empty_key))
            return slot_idx;
    }
    return -1;
}
