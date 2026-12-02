// FUN_02088e58 - readable. matched: src/arm9/FUN_02088e58.c
/* Reset the ItemInfoWin view state and store the 0-based page index from a 1-based page number. */
#include <psz_net.h>

void ItemInfoWin_SetPage(ItemInfoWin *win, u32 page_num)
{
    ItemInfoWin_ResetView(win);
    win->page_idx = page_num - 1;
}
