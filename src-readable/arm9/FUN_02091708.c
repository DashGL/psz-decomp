// FUN_02091708 - readable. matched: src/arm9/FUN_02091708.c
/* Draw the animated field HUD gauge icon onto the primary or secondary display sheet when active. */
#include <psz_ui_v6.h>

void FieldHudGauge_DrawAnimatedIcon(void)
{
    UiSpriteDesc icon_desc;
    u16 anim_frame;

    if (UiV6_HudGaugeIsVisible(g_FieldHudGaugeCtrl)) {
        UiV6_HudRenderBegin();
        icon_desc.sprite_id = 0;
        icon_desc.param_a = 0;
        icon_desc.param_b = 0;
        icon_desc.pos_x = HUD_GAUGE_ICON_X;
        icon_desc.pos_y = HUD_GAUGE_ICON_Y;
        anim_frame = UiV6_HudGaugeGetAnimFrame();
        if (UiV6_HudGaugeUsePrimary(g_FieldHudGaugeCtrl)) {
            icon_desc.sprite_id = anim_frame + HUD_GAUGE_FRAME_BASE_PRI;
            UiV6_GetHudMainSheet(UiV6_GetHudDisplayMgr());
            UiV6_DrawSpriteDesc(&icon_desc, UiV6_GetHudMainSheet(UiV6_GetHudDisplayMgr()));
        } else {
            icon_desc.sprite_id = anim_frame + HUD_GAUGE_FRAME_BASE_SEC;
            UiV6_GetHudSubSheet(UiV6_GetHudDisplayMgr());
            UiV6_DrawSpriteDesc(&icon_desc, UiV6_GetHudSubSheet(UiV6_GetHudDisplayMgr()));
        }
        UiV6_HudRenderEnd();
    }
}
