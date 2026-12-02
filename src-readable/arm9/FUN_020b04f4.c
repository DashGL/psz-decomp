// FUN_020b04f4 - readable. matched: src/arm9/FUN_020b04f4.c
/* Search the item bag slots for the first entry whose resolved 32-bit key matches the query key. */
#include <psz_ui_v3.h>

s32 ItemBag_FindByKey(ItemBagObj *bag, const void *key)
{
    u32 target_id = ItemKey_ResolveId(key);
    s32 slot_count = bag->capacity;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < slot_count; slot_idx++)
        if (ItemKey_ResolveId(&bag->slots[slot_idx]) == target_id)
            return slot_idx;
    return ITEM_BAG_SLOT_INVALID;
}
