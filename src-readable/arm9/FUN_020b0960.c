// FUN_020b0960 - readable. matched: src/arm9/FUN_020b0960.c
/* Construct an equipment bag view over slot and flag arrays with active and max counts. */
#include <psz_ui_v2.h>

EquipBag *EquipBag_Ctor(EquipBag *bag, ItemBagSlot *slot_array, u32 *flag_array,
                        u32 active_cnt, s16 max_cap)
{
    bag->vtable = g_EquipBagVtable;
    bag->slots = slot_array;
    bag->equip_flags = flag_array;
    bag->active_count = active_cnt;
    bag->max_capacity = max_cap;
    return bag;
}
