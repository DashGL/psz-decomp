// FUN_02088cd0 - readable. matched: src/arm9/FUN_02088cd0.c
/* Refresh and render the active page (0..3) of the item description panel when its archive is loaded. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void ItemDescPanel_Render(ItemDescPanelCtrl *panel, PlayerViewBase *owner_view)
{
    if (ArcMgr_IsLoaded(ArcMgr_GetInstance(), panel->archive_handle)) {
        if (!ItemDescPanel_RefreshSelection(panel, panel->item_key)) {
            UiSprite_SetVisible(panel->sprite_a, 0);
            UiSprite_SetVisible(panel->sprite_b, 0);
            panel->refresh_state = 0;
        }
        if (!ItemDescPanel_IsHidden(panel)) {
            if (!owner_view)
                panel->owner_view = UIV7_LOCAL_PLAYER_COMPOSITE();
            else
                panel->owner_view = owner_view;
            ItemDescPanel_DrawHeader(panel);
            ItemDescPanel_DrawPageNav(UIV7_AS_PTR(ItemDescNavPanel, panel));
            switch (panel->page_mode) {
            case 0:
                ItemDescPanel_DrawPage0(panel);
                break;
            case 1:
                ItemDescPanel_DrawPage1(panel);
                break;
            case 2:
                ItemDescPanel_DrawPage2(panel);
                break;
            case 3:
                ItemDescPanel_DrawPage3(panel);
                break;
            }
            panel->owner_view = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif
