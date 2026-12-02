// FUN_020afe98 - readable. matched: src/arm9/FUN_020afe98.c
/* Return arr->slots[slot_idx] when slot_idx is in [0, 27], otherwise 0. */
#include <psz_shop_ui.h>

u32 ShopStateArray_Get(const ShopStateArray *arr, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < SHOP_STATE_ARRAY_COUNT)
        return arr->slots[slot_idx];
    return 0;
}
