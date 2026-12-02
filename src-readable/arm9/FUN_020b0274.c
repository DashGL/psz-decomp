// FUN_020b0274 - readable. matched: src/arm9/FUN_020b0274.c
/* Return 1 if the item bag contains an equipped slot matching the given item key. */
#include <psz_ui_v2.h>

s32 ItemBag_HasEquippedItem(ItemBag *bag, void *item_key)
{
    if (ItemBag_FindItemSlot(bag, item_key, 1) != ITEM_BAG_SLOT_NONE)
        return 1;
    return 0;
}
