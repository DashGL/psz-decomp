// FUN_020aff8c - readable. matched: src/arm9/FUN_020aff8c.c
/* Advance the shop scroll log position by delta when allowed and mark the view dirty. */
#include <psz_ui_v2.h>

void ShopScrollLog_Scroll(ShopScrollLog *scroll_log, s32 delta)
{
    if (ShopScrollList_CanScrollBy(scroll_log, delta)) {
        scroll_log->scroll_pos += delta;
        scroll_log->dirty_flag = 1;
    }
}
