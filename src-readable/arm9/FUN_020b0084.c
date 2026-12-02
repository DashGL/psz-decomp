// FUN_020b0084 - readable. matched: src/arm9/FUN_020b0084.c
/* Clear every item slot up to the bag's maximum capacity as well as the fallback dummy slot. */
#include <psz_ui_v2.h>

void ItemBag_ClearAllSlots(ItemBag *bag)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < bag->max_capacity; slot_idx++)
        BattleItemEntry_Clear(&bag->slots[slot_idx]);
    BattleItemEntry_Clear(g_ItemBagDummySlot);
}
