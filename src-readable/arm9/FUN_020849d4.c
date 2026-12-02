// FUN_020849d4 - readable. matched: src/arm9/FUN_020849d4.c
/* Return an item slot's quantity (1 if unstackable, full word for Meseta, or packed upper 10 bits). */
#include <psz_gameplay_v5.h>

u32 ItemSlot_GetQuantity(ItemSlotRecord *slot)
{
    if (ItemSlot_HasQuantity(slot)) {
        ItemKey4 key_copy = slot->key;

        if (ItemKey_HasCategory(&key_copy, ITEM_CAT_MESETA))
            return slot->packed_data;
        return GP5_ITEM_PACKED_QTY_GET(slot->packed_data);
    }
    return 1;
}
