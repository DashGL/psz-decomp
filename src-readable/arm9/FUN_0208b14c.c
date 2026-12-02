// FUN_0208b14c - readable. matched: src/arm9/FUN_0208b14c.c
/* Cycle the item info window's active page on L/R shoulder input and reset labels when changed. */
#include <psz_ui_v4.h>

void ItemInfoWin_UpdatePageInput(ItemInfoWin *win)
{
    s32 page_total = ItemInfoWin_GetPageCount(win);
    s32 prev_page = win->page_index;

    if (Input_IsKeyPressed(ITEM_INFO_KEY_NEXT) && !Input_IsKeyHeld(ITEM_INFO_KEY_PREV)) {
        ++win->page_index;
        if (win->page_index > page_total - 1)
            win->page_index = 0;
    }
    if (Input_IsKeyPressed(ITEM_INFO_KEY_PREV) && !Input_IsKeyHeld(ITEM_INFO_KEY_NEXT)) {
        --win->page_index;
        if (win->page_index < 0)
            win->page_index = page_total - 1;
    }
    if (win->page_index >= page_total)
        win->page_index = 0;
    if (win->page_index != prev_page) {
        UiSfx_Play(0, ITEM_INFO_SFX_CURSOR, 0, 0, ITEM_INFO_SFX_NONE);
        win->scroll_timer = 0;
        UiLabel_SetVisible(win->primary_label, 0);
        UiLabel_SetVisible(win->secondary_label, 0);
    }
}
