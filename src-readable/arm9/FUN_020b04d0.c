// FUN_020b04d0 - readable. matched: src/arm9/FUN_020b04d0.c
/* Adjust the item bag's active slot count by delta, clamping between 0 and max capacity. */
#include <psz_ui_v2.h>

s32 ItemBag_AdjustCapacity(ItemBag *bag, s32 delta)
{
    bag->active_count += delta;
    if (bag->active_count < 0)
        bag->active_count = 0;
    else if (bag->max_capacity < bag->active_count)
        bag->active_count = bag->max_capacity;
    return bag->active_count;
}
