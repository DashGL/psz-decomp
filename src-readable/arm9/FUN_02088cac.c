// FUN_02088cac - readable. matched: src/arm9/FUN_02088cac.c
/* Destroy and free the singleton ItemInfoWin instance if allocated and clear its global pointer. */
#include <psz_net.h>

extern ItemInfoWin *g_ItemInfoWin;

void ItemInfoWin_Destroy(void)
{
    ItemInfoWin *win = g_ItemInfoWin;

    if (win) {
        if (win) {
            ItemInfoWin_Dtor(win);
            psz_delete(win);
        }
        g_ItemInfoWin = 0;
    }
}
