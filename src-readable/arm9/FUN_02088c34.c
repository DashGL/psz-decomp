// FUN_02088c34 - readable. matched: src/arm9/FUN_02088c34.c
/* Hide and destroy the item detail panel sprites and release its UI archive handle. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

ItemDescPanelCtrl *ItemDescPanel_Dtor(ItemDescPanelCtrl *panel)
{
    UiSprite_SetVisible(panel->sprite_a, 0);
    UiSprite_SetVisible(panel->sprite_b, 0);
    if (panel->sprite_a) {
        delete panel->sprite_a;
        panel->sprite_a = 0;
    }
    if (panel->sprite_b) {
        delete panel->sprite_b;
        panel->sprite_b = 0;
    }
    ArcMgr_ReleaseHandle(ArcMgr_GetInstance(), &panel->archive_handle);
    return panel;
}

#ifdef __cplusplus
}
#endif
