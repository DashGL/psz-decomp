// FUN_0208ae24 - readable. matched: src/arm9/FUN_0208ae24.c
/* Draw the Mag's Photon Blast badge icon and attribute level inside the item description panel. */
#include <psz_ui_v7.h>

void ItemDescPanel_DrawMagAttr(ItemDescNavPanel *panel, MagItemRaw *mag_item)
{
    UiV7PairFx lv_pos;
    u8 *pb_ptr;
    void *num_renderer = UiNumber_GetRenderer();
    s32 badge_icon;
    s32 slot_off;
    s32 pb_level;

    if (!num_renderer)
        return;
    badge_icon = 0;
    slot_off = ItemDescPanel_GetMagAttrOffset(panel, mag_item);
    pb_ptr = mag_item->pb_codes;
    switch (pb_ptr[slot_off]) {
    case MAG_PB_CODE_FLOIR:
        badge_icon = MAG_PB_SPR_BASE + 0;
        break;
    case MAG_PB_CODE_MIDGUL:
        badge_icon = MAG_PB_SPR_BASE + 1;
        break;
    case MAG_PB_CODE_PACIFAL:
        badge_icon = MAG_PB_SPR_BASE + 2;
        break;
    case MAG_PB_CODE_GRANIR:
        badge_icon = MAG_PB_SPR_BASE + 3;
        break;
    case MAG_PB_CODE_FLOIR_ALT:
        badge_icon = MAG_PB_SPR_BASE + 4;
        break;
    case MAG_PB_CODE_SPECIAL:
        badge_icon = MAG_PB_SPR_SPECIAL;
        break;
    }
    UiSprite_DrawIconAt(MAG_PB_ICON_FRAME, MAG_PB_ICON_FRAME_X, MAG_PB_ICON_FRAME_Y, panel->archive_handle);
    UiSprite_DrawIconAt(badge_icon, MAG_PB_ICON_BADGE_X, MAG_PB_ICON_FRAME_Y, panel->archive_handle);
    UiSprite_DrawIconAt(6, MAG_PB_ICON_LV_X, MAG_PB_ICON_LV_Y, CommonUi_GetSecondaryHandle(CommonUi_GetInstance()));
    pb_level = MagAttr_GetDisplayLevel(pb_ptr[slot_off], mag_item->pb_levels[slot_off]);
    lv_pos = UIV7_LOAD_PAIR_OFF(g_ItemAttrUiPosTable, 0x64);
    UiNumber_Draw(num_renderer, &lv_pos, 2, 2, pb_level, -1, -1, 8, 0);
    UiSprite_DrawIconAt(2, MAG_PB_ICON_MARK_X, MAG_PB_ICON_LV_Y, CommonUi_GetSecondaryHandle(CommonUi_GetInstance()));
}
