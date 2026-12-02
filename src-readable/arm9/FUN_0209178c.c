// FUN_0209178c - readable. matched: src/arm9/FUN_0209178c.c
/* Submit an item's preview category icon and optional non-meseta frame sprite on the main HUD sheet. */
#include <psz_ui_v6.h>

#pragma opt_dead_assignments off
void ItemPreview_DrawCategoryIcon(ItemCodeKey *item_key)
{
    UiSpriteDesc icon_desc;
    s32 icon_id = UiV6_GetItemCategoryIcon(item_key);

    icon_desc.sprite_id = 0;
    icon_desc.param_a = 0;
    icon_desc.param_b = 0;
    if (icon_id > 0) {
        icon_desc.sprite_id = icon_id;
        if (item_key->bytes[0] == ITEM_KIND_MESETA) {
            icon_desc.pos_x = ITEM_PREVIEW_ICON_X;
            icon_desc.pos_y = ITEM_PREVIEW_MESETA_ICON_Y;
        } else {
            icon_desc.pos_x = ITEM_PREVIEW_ICON_X;
            icon_desc.pos_y = ITEM_PREVIEW_STD_ICON_Y;
        }
        UiV6_DrawSpriteDesc(&icon_desc, UiV6_GetHudMainSheet(UiV6_GetHudDisplayMgr()));
    }
    if (item_key->bytes[0] != ITEM_KIND_MESETA &&
        !(item_key->bytes[0] == ITEM_KIND_WEAPON && item_key->bytes[1] == ITEM_SUBKIND_SPECIAL_WEAPON)) {
        icon_desc.sprite_id = ITEM_PREVIEW_FRAME_ICON_ID;
        icon_desc.pos_x = ITEM_PREVIEW_FRAME_X;
        icon_desc.pos_y = ITEM_PREVIEW_FRAME_Y;
        UiV6_DrawSpriteDesc(&icon_desc, UiV6_GetHudMainSheet(UiV6_GetHudDisplayMgr()));
    }
}
