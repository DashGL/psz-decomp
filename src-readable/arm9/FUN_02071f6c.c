// FUN_02071f6c - readable. matched: src/arm9/FUN_02071f6c.c
/* Project a damage popup slot into screen space and submit a clamped Miss icon sprite. */
#include <psz_action_ui.h>

void DamagePopupMgr_DrawMissIcon(DamagePopupMgr *mgr, DamagePopupSlot *popup)
{
    u32 proj_x;
    u32 proj_y;
    DamagePopupDrawReq draw_req;

    if (popup->life_frames >= DAMAGE_POPUP_LIFE_MAX)
        return;
    proj_x = 0;
    proj_y = 0;
    if (WorldPos_ProjectToScreen(popup->world_data, &proj_x, &proj_y))
        return;
    vec16_zero(&draw_req.header);
    draw_req.header.x = DAMAGE_POPUP_MISS_GLYPH;
    draw_req.screen_x = ACTION_UI_SUB_ADD_S16_SH12(proj_x, DAMAGE_POPUP_MISS_X_BIAS, popup->x_offset);
    draw_req.screen_y = proj_y << FX32_SHIFT;
    if (ActionUi_AsS32(draw_req.screen_y) >= DAMAGE_POPUP_MAX_SCREEN_Y)
        draw_req.screen_y = DAMAGE_POPUP_MAX_SCREEN_Y;
    SubHudSprite_Submit(&draw_req, mgr->sprite_layer);
}
