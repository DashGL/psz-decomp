// FUN_020b0528 - readable. matched: src/arm9/FUN_020b0528.c
/* Construct an item bag view over an existing slot array with active and max counts. */
#include <psz_ui_v2.h>

ItemBag *ItemBag_Ctor(ItemBag *bag, ItemBagSlot *slot_array, u32 active_cnt, u32 max_cap)
{
    bag->vtable = g_ItemBagVtable;
    bag->slots = slot_array;
    bag->active_count = active_cnt;
    bag->max_capacity = max_cap;
    return bag;
}
