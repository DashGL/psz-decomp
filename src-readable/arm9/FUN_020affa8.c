// FUN_020affa8 - readable. matched: src/arm9/FUN_020affa8.c
/* Return 1 if shifting scroll_top by delta remains within [0, capacity - 3]. */
#include <psz_shop_ui.h>

int ShopScrollList_CanScrollBy(const ShopScrollList *list, int delta)
{
    int target_top = list->scroll_top + delta;

    if (target_top >= 0 && target_top <= list->capacity - SHOP_SCROLL_VISIBLE_MIN)
        return 1;
    return 0;
}
