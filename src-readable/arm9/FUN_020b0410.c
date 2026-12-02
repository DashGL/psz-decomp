// FUN_020b0410 - readable. matched: src/arm9/FUN_020b0410.c
/* Validate a non-empty item bag slot against an optional minimum stack count, or return -1. */
#include <psz_ui_v2.h>

s32 ItemBag_FindMatchingSlot(ItemBag *bag, s32 slot_idx, s32 min_stack)
{
    if (slot_idx >= 0 && slot_idx < bag->active_count &&
        !PlayerEquipItem_IsEmpty(&bag->slots[slot_idx])) {
        if (min_stack < 0)
            return slot_idx;
        if (SaveItem_GetStackCount(&bag->slots[slot_idx]) >= min_stack)
            return slot_idx;
    }
    return ITEM_BAG_SLOT_NONE;
}
