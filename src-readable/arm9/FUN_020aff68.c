// FUN_020aff68 - readable. matched: src/arm9/FUN_020aff68.c
/* Return the wrapped row pointer corresponding to visible_idx relative to scroll_top. */
#include <psz_shop_ui.h>

ShopScrollRow *ShopScrollList_GetVisibleRow(ShopScrollList *list, int visible_idx)
{
    return ShopScrollList_GetWrappedRow(list, visible_idx + list->scroll_top);
}
