// FUN_0208b58c - readable. matched: src/arm9/FUN_0208b58c.c
/* Select the rare-special or standard item icon sprite and submit it at the offset slot position. */
#include <psz_ui_v6.h>

void ItemSlot_DrawIcon(void *panel, ItemSlotEntry *item, UiVec2Fx *slot_pos)
{
    s32 icon_id;
    void *sheet;
    ItemCodeKey key_copy;

    if (ItemSlot_IsRareEquippedMax(panel, item) == 1) {
        icon_id = UiV6_GetSpecialItemIcon(panel, item);
        sheet = UiV6_GetHudSubSheet(UiV6_GetHudDisplayMgr());
        UiV6_DrawSpriteAt(UIV6_TO_U16(icon_id), slot_pos->x + ITEM_SLOT_ICON_OFFSET_X, slot_pos->y, sheet);
    } else {
        key_copy = item->key;
        icon_id = UiV6_GetStdItemIcon(panel, &key_copy);
        sheet = UiV6_GetHudMainSheet(UiV6_GetHudDisplayMgr());
        if (icon_id > 0)
            UiV6_DrawSpriteAt(UIV6_TO_U16(icon_id), slot_pos->x + ITEM_SLOT_ICON_OFFSET_X, slot_pos->y, sheet);
    }
}
