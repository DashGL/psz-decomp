// FUN_02088ee8 - readable. matched: src/arm9/FUN_02088ee8.c
/* Hide both primary and secondary text layers owned by the ItemInfoWin. */
#include <psz_net.h>

void ItemInfoWin_HideLabels(ItemInfoWin *win)
{
    TextLayer_SetVisible(win->primary_label, 0);
    TextLayer_SetVisible(win->secondary_label, 0);
}
