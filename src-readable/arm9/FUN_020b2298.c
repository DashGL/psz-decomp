// FUN_020b2298 - readable. matched: src/arm9/FUN_020b2298.c
/* Render the sub-map HUD's status mode icon and cursor row indicator inside a render scope. */
#include <psz_ui_v6.h>

s32 SubMapHud_RenderStatusIcons(SubMapHudCtrl *hud)
{
    UiSpriteDesc mode_desc;
    UiSpriteDesc cursor_desc;
    s32 is_visible;

    UiV6_HudRenderBegin();
    is_visible = (hud->display_mode == 1 || hud->display_mode == 2);
    if (is_visible) {
        UiV6_ZeroVec16(&mode_desc);
        UiV6_HudPromptDescInit(&mode_desc);
        mode_desc.pos_x = SUBMAP_HUD_ICON_X;
        mode_desc.pos_y = SUBMAP_HUD_ICON_Y;
        if (hud->display_mode == 1)
            mode_desc.sprite_id = 1;
        else if (hud->display_mode == 2)
            mode_desc.sprite_id = 0;
        UiV6_DrawSpriteToHandle(&mode_desc, hud->sprite_layer);
    }
    if (is_visible) {
        UiV6_ZeroVec16(&cursor_desc);
        UiV6_HudPromptDescInit(&cursor_desc);
        cursor_desc.pos_x = SUBMAP_HUD_CURSOR_X;
        cursor_desc.pos_y = SUBMAP_HUD_CURSOR_BASE_Y + (hud->cursor_row * 3 << 14);
        cursor_desc.sprite_id = SUBMAP_HUD_CURSOR_SPRITE_ID;
        UiV6_DrawSpriteToHandle(&cursor_desc, hud->sprite_layer);
    }
    UiV6_HudRenderEnd();
    return 0;
}
