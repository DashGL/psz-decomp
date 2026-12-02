// FUN_02088e10 - readable. matched: src/arm9/FUN_02088e10.c
/* Assign a new item descriptor and display parameters to the item info window and hide its labels. */
#include <psz_ui_v4.h>

void ItemInfoWin_SetItemDesc(ItemInfoWin *win, const ItemInfoDesc *item_desc, s32 param_a, s32 param_b)
{
    ItemInfoSub_Reset(win->sub_ctrl, win);
    win->header = item_desc->header;
    win->params = item_desc->params;
    win->arg_a = param_a;
    win->arg_b = param_b;
    win->scroll_timer = 0;
    UiLabel_SetVisible(win->primary_label, 0);
    UiLabel_SetVisible(win->secondary_label, 0);
}
