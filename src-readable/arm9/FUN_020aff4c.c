// FUN_020aff4c - readable. matched: src/arm9/FUN_020aff4c.c
/* Return the cyclic row pointer in list->rows wrapping row_idx modulo list->capacity. */
#include <psz_shop_ui.h>

ShopScrollRow *ShopScrollList_GetWrappedRow(ShopScrollList *list, int row_idx)
{
    int cap = list->capacity;
    int wrapped = (row_idx + cap) % cap;

    return &list->rows[wrapped];
}
