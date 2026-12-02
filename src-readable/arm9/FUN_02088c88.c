// FUN_02088c88 - readable. matched: src/arm9/FUN_02088c88.c
/* Lazily allocate and construct the 96-byte singleton ItemInfoWin instance. */
#include <psz_net.h>

extern ItemInfoWin *g_ItemInfoWin;

void ItemInfoWin_Create(void)
{
    if (!g_ItemInfoWin) {
        ItemInfoWin *win = psz_new(ITEM_INFO_WIN_SIZE);

        if (win)
            win = ItemInfoWin_Ctor(win);
        g_ItemInfoWin = win;
    }
}
