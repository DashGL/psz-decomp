// FUN_020b3088 - readable. matched: src/arm9/FUN_020b3088.c
/* Render animated action or loading-spinner prompt icons on the sub-display sprite layer. */
#include <psz_ui_v6.h>

void SubDisplayPrompt_DrawIcons(SubDisplayPromptCtrl *ctrl, u32 prompt_mode)
{
    UiSpriteDesc action_desc;
    UiSpriteDesc spin_desc;

    UiV6_HudRenderBegin();
    if (prompt_mode <= 1u) {
        UiV6_ZeroVec16(&action_desc);
        UiV6_HudPromptDescInit(&action_desc);
        action_desc.pos_x = SUBDISP_ICON_X;
        action_desc.pos_y = SUBDISP_ICON_Y;
        action_desc.sprite_id = UiV6_HudGaugeGetAnimFrame();
        if (action_desc.sprite_id >= 4)
            action_desc.sprite_id = 3;
        if (prompt_mode)
            action_desc.sprite_id += 4;
        UiV6_DrawSpriteToHandle(&action_desc, ctrl->sprite_layer);
    } else {
        UiV6_ZeroVec16(&spin_desc);
        UiV6_HudPromptDescInit(&spin_desc);
        spin_desc.pos_x = SUBDISP_SPIN_X;
        spin_desc.pos_y = SUBDISP_SPIN_Y;
        if (prompt_mode == 2u) {
            spin_desc.sprite_id = ctrl->anim_frame / SUBDISP_SPIN_FRAME_DIV + SUBDISP_SPIN_BASE_ID;
            UiV6_DrawSpriteToHandle(&spin_desc, ctrl->sprite_layer);
            ++ctrl->anim_frame;
            if (ctrl->anim_frame >= SUBDISP_SPIN_FRAME_MAX)
                ctrl->anim_frame = 0;
        }
        spin_desc.sprite_id = SUBDISP_SPIN_OVERLAY_ID;
        UiV6_DrawSpriteToHandle(&spin_desc, ctrl->sprite_layer);
    }
    UiV6_HudRenderEnd();
}
