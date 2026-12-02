// FUN_020af194 - readable. matched: src/arm9/FUN_020af194.c
/* Advance a shop list cursor up or down and wrap the visible row index at the list ends. */
#include <psz_ui_v3.h>

s32 ShopListCursor_Step(ShopListCursor *cursor, s32 unused_arg, s32 direction)
{
    s32 moved = ListCursor_Move(cursor, direction, 1, 0);
    s32 total_items = cursor->item_count;
    s32 page_limit = total_items < SHOP_LIST_VISIBLE_ROWS ? total_items : SHOP_LIST_VISIBLE_ROWS;

    if (direction == SHOP_LIST_DIR_UP) {
        if (cursor->visible_row > 0)
            cursor->visible_row--;
        else if (total_items - 1 == cursor->selected_index)
            cursor->visible_row = page_limit - 1;
    } else if (direction == SHOP_LIST_DIR_DOWN) {
        if (cursor->visible_row < page_limit - 1)
            cursor->visible_row++;
        else if (cursor->selected_index == 0)
            cursor->visible_row = 0;
    }
    return moved;
}
