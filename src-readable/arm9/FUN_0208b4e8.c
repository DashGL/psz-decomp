// FUN_0208b4e8 - readable. matched: src/arm9/FUN_0208b4e8.c
/* Reset ItemInfoWin page/label flags, hide both text layers, and clear the four cached IDs. */
#include <psz_net.h>

void ItemInfoWin_ResetView(ItemInfoWin *win)
{
    s32 slot_idx;

    win->page_idx = 0;
    win->label_loaded = 0;
    TextLayer_SetVisible(win->primary_label, 0);
    TextLayer_SetVisible(win->secondary_label, 0);
    for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++)
        win->cached_ids[slot_idx] = NET_SENTINEL_NONE;
}
