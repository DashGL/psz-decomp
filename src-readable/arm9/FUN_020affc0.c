// FUN_020affc0 - readable. matched: src/arm9/FUN_020affc0.c
/* Set list->scroll_top to top_idx and mark the scroll list dirty. */
#include <psz_shop_ui.h>

void ShopScrollList_SetScrollTop(ShopScrollList *list, u32 top_idx)
{
    list->scroll_top = top_idx;
    list->dirty = 1;
}
