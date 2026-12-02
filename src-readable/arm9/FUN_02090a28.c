// FUN_02090a28 - readable. matched: src/arm9/FUN_02090a28.c
/* Toggle the optional HUD prompt sprite and submit flag-selected action icon overlays inside a render scope. */
#include <psz_ui_v6.h>

void FieldHudPrompt_RenderOverlays(FieldHudPromptCtrl *ctrl)
{
    UiSpriteDesc desc_a;
    UiSpriteDesc desc_b;
    UiSpriteDesc desc_c;

    if (ctrl->prompt_flags & HUD_PROMPT_FLAG_SPRITE_ON) {
        if (ctrl->toggle_sprite)
            UiV6_PromptSpriteSetVisible(ctrl->toggle_sprite, 1);
    } else if (ctrl->prompt_flags & HUD_PROMPT_FLAG_SPRITE_OFF) {
        if (ctrl->toggle_sprite)
            UiV6_PromptSpriteSetVisible(ctrl->toggle_sprite, 0);
    }
    UiV6_HudRenderBegin();
    if (ctrl->prompt_flags & HUD_PROMPT_FLAG_ICON_A_0) {
        UiV6_ZeroVec16(&desc_a);
        UiV6_HudPromptDescInit(&desc_a);
        desc_a.sprite_id = 0;
        desc_a.pos_x = HUD_PROMPT_ICON_X;
        desc_a.pos_y = HUD_PROMPT_MAIN_ICON_Y;
        UiV6_DrawSpriteDesc(&desc_a, ctrl->main_layer);
    } else if (ctrl->prompt_flags & HUD_PROMPT_FLAG_ICON_A_1) {
        UiV6_ZeroVec16(&desc_b);
        UiV6_HudPromptDescInit(&desc_b);
        desc_b.sprite_id = 1;
        desc_b.pos_x = HUD_PROMPT_ICON_X;
        desc_b.pos_y = HUD_PROMPT_MAIN_ICON_Y;
        UiV6_DrawSpriteDesc(&desc_b, ctrl->main_layer);
    } else if (ctrl->prompt_flags & HUD_PROMPT_FLAG_ICON_B_0) {
        UiV6_ZeroVec16(&desc_c);
        UiV6_HudPromptDescInit(&desc_c);
        desc_c.sprite_id = 0;
        desc_c.pos_x = HUD_PROMPT_ICON_X;
        desc_c.pos_y = HUD_PROMPT_MAIN_ICON_Y;
        UiV6_DrawSpriteDesc(&desc_c, ctrl->sub_layer);
    } else if (ctrl->prompt_flags & HUD_PROMPT_FLAG_ICON_B_1) {
        UiSpriteDesc desc_d;
        UiV6_ZeroVec16(&desc_d);
        UiV6_HudPromptDescInit(&desc_d);
        desc_d.sprite_id = 1;
        desc_d.pos_x = HUD_PROMPT_ICON_X;
        desc_d.pos_y = HUD_PROMPT_MAIN_ICON_Y;
        UiV6_DrawSpriteDesc(&desc_d, ctrl->sub_layer);
    }
    if (ctrl->prompt_flags & HUD_PROMPT_FLAG_SUB_OVERLAY) {
        UiSpriteDesc desc_e;
        UiV6_ZeroVec16(&desc_e);
        UiV6_HudPromptDescInit(&desc_e);
        desc_e.sprite_id = HUD_PROMPT_SUB_ICON_ID;
        desc_e.pos_x = HUD_PROMPT_ICON_X;
        desc_e.pos_y = HUD_PROMPT_SUB_ICON_Y;
        UiV6_DrawSpriteDesc(&desc_e, ctrl->sub_layer);
    }
    UiV6_HudRenderEnd();
}
