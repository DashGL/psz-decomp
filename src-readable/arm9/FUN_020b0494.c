// FUN_020b0494 - readable. matched: src/arm9/FUN_020b0494.c
/* Count all non-empty item slots in an ItemStorageBag. */
#include <psz_shop_ui.h>

int ItemBag_CountOccupied(const ItemStorageBag *bag)
{
    int occupied = 0;
    int slot_idx;

    for (slot_idx = 0; slot_idx < bag->count; slot_idx++) {
        ItemKey4 slot_key = bag->entries[slot_idx].key;

        if (!ItemKey_IsEmpty(&slot_key))
            occupied++;
    }
    return occupied;
}
