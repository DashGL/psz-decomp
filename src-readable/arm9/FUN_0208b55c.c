// FUN_0208b55c - readable. matched: src/arm9/FUN_0208b55c.c
/* Build the stat box payload and draw the resolved secondary badge icon when positive. */
#include <psz_ui_v4.h>

void ItemStatBox_DrawSecondaryBadge(ItemStatBox *stat_box, void *item_arg, s32 selector, u32 *payload_buf)
{
    s32 badge_id;

    ItemStatBox_BuildPayload(stat_box, item_arg, payload_buf);
    badge_id = ItemStatBox_ResolveBadgeId(stat_box, item_arg, selector);
    if (badge_id > 0)
        Ui_DrawStatBadge(badge_id, payload_buf[0], payload_buf[1], stat_box->palette_flags);
}
