// FUN_02084a1c - readable. matched: src/arm9/FUN_02084a1c.c
/* Store an item slot's quantity as a full word for Meseta or in the packed upper 10 bits. */
#include <psz_gameplay_v5.h>

void ItemSlot_SetQuantity(ItemSlotRecord *slot, u32 quantity)
{
    if (ItemSlot_HasQuantity(slot)) {
        ItemKey4 key_copy = slot->key;

        if (ItemKey_HasCategory(&key_copy, ITEM_CAT_MESETA))
            slot->packed_data = quantity;
        else
            slot->packed_data = GP5_ITEM_PACKED_QTY_SET(slot->packed_data, quantity);
    }
}
