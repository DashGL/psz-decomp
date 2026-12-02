// FUN_020b00ac - readable. matched: src/arm9/FUN_020b00ac.c
/* Return the indexed item slot when in range, else clear and return the fallback dummy slot. */
#include <psz_ui_v2.h>

ItemBagSlot *ItemBag_GetSlotOrDummy(ItemBag *bag, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < bag->active_count)
        return &bag->slots[slot_idx];
    BattleItemEntry_Clear(g_ItemBagDummySlot);
    return g_ItemBagDummySlot;
}
