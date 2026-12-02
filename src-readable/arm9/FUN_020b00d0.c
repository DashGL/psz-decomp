// FUN_020b00d0 - readable. matched: src/arm9/FUN_020b00d0.c
/* Return pointer to bag->entries[slot_idx] when in bounds, otherwise NULL. */
#include <psz_shop_ui.h>

ItemBagEntry *ItemBag_GetSlot(ItemStorageBag *bag, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < bag->count)
        return &bag->entries[slot_idx];
    return 0;
}
