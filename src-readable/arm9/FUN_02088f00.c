// FUN_02088f00 - readable. matched: src/arm9/FUN_02088f00.c
/* Draw the item description panel's L/R shoulder prompts and current/total page counter. */
#include <psz_ui_v7.h>

void ItemDescPanel_DrawPageNav(ItemDescNavPanel *panel)
{
    UiV7SpriteDesc spr;
    UiV7PairFx num_pos;
    s32 btn_l_x[2];

    UiV7_ZeroVec16(&spr);
    spr.y = ITEM_NAV_BASE_Y;
    {
        void *num_renderer = UiNumber_GetRenderer();
        s32 ui_handle = CommonUi_GetPrimaryHandle(CommonUi_GetInstance());
        s32 pressed = UIV7_IS_NONZERO(Pad_IsHeld(ITEM_NAV_BTN_L_MASK));
        s32 btn_r_x[2];

        *UIV7_AS_PTR(UiV7PairFx, btn_l_x) = UIV7_LOAD_PAIR(g_ItemNavButtonXTable, 11);
        spr.icon_id = ITEM_NAV_ICON_L;
        spr.x = btn_l_x[pressed];
        UiSprite_DrawDesc(&spr, ui_handle);
        pressed = UIV7_IS_NONZERO(Pad_IsHeld(ITEM_NAV_BTN_R_MASK));
        *UIV7_AS_PTR(UiV7PairFx, btn_r_x) = UIV7_LOAD_PAIR(g_ItemNavButtonXTable, 1);
        spr.icon_id = ITEM_NAV_ICON_R;
        spr.x = btn_r_x[pressed];
        UiSprite_DrawDesc(&spr, ui_handle);
        spr.icon_id = ITEM_NAV_ICON_PREV;
        spr.x = ITEM_NAV_PREV_X;
        UiSprite_DrawDesc(&spr, panel->archive_handle);
        num_pos.x = ITEM_NAV_CUR_PAGE_X;
        num_pos.y = ITEM_NAV_TEXT_Y;
        UiNumber_Draw(num_renderer, &num_pos, 0, 1, panel->page_index + 1, -1, -1, 8, 0);
        spr.icon_id = ITEM_NAV_ICON_SLASH;
        spr.x = ITEM_NAV_SLASH_X;
        spr.y = ITEM_NAV_TEXT_Y;
        UiSprite_DrawDesc(&spr, ui_handle);
        num_pos.x = ITEM_NAV_MAX_PAGE_X;
        UiNumber_Draw(num_renderer, &num_pos, 0, 1, ItemDescPanel_GetPageCount(panel), -1, -1, 8, 0);
        spr.icon_id = ITEM_NAV_ICON_NEXT;
        spr.x = ITEM_NAV_NEXT_X;
        spr.y = ITEM_NAV_BASE_Y;
        UiSprite_DrawDesc(&spr, panel->archive_handle);
    }
}
