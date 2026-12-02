// FUN_020b025c - readable. matched: src/arm9/FUN_020b025c.c
/* Return 1 if the item bag contains any slot matching the given item key. */
#include <psz_ui_v2.h>

s32 ItemBag_HasItem(ItemBag *bag, void *item_key)
{
    if (ItemBag_FindItemSlot(bag, item_key, 0) != ITEM_BAG_SLOT_NONE)
        return 1;
    return 0;
}
