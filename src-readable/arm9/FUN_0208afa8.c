// FUN_0208afa8 - readable. matched: src/arm9/FUN_0208afa8.c
/* Draw the item description sprite and lazily render its header text into the window text layer. */
#include <psz_net_ext.h>

void ItemDescWin_DrawHeader(ItemDescWin *win, u8 *desc_buf)
{
    s32 offset;

    UiSprite_DrawAt(ITEM_DESC_DRAW_KIND, ITEM_DESC_DRAW_X, ITEM_DESC_DRAW_Y, win->icon_param);
    offset = ItemDescWin_ResolveOffset(win, desc_buf);
    if (!win->header_drawn) {
        void *label_str = TextTable_LookupString((desc_buf + offset)[2], 0);

        if (label_str) {
            TextLayer_DrawControlStr(win->text_layer, label_str, ITEM_DESC_TEXT_X, ITEM_DESC_TEXT_Y, ITEM_DESC_TEXT_ALIGN);
            win->header_drawn = 1;
        }
    }
}
