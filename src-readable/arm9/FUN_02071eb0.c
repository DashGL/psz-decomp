// FUN_02071eb0 - readable. matched: src/arm9/FUN_02071eb0.c
/* Project and draw a prefixed critical/special damage popup's digits while under age 30. */
#include <psz_gameplay_v5.h>

void DamagePopup_DrawCritDigits(DamagePopupMgr *mgr, PopupRequest *req)
{
    s32 proj_x, proj_y;
    PopupDrawSprite sprite;
    s16 digit_buf[POPUP_DIGIT_SLOTS];

    if (req->duration >= POPUP_CRIT_MAX_AGE)
        return;
    proj_x = 0;
    proj_y = 0;
    if (ScreenProj_WorldToScreen(&req->pos, &proj_x, &proj_y))
        return;
    GP5_POPUP_DRAW_INIT(&sprite);
    sprite.glyph_id = POPUP_GLYPH_CRIT_PREFIX;
    sprite.screen_x = GP5_FX32_FROM_INT(proj_x - POPUP_X_ORIGIN_OFFSET);
    sprite.screen_y = GP5_FX32_FROM_INT(proj_y);
    if (sprite.screen_y >= POPUP_Y_CLAMP_FX)
        sprite.screen_y = POPUP_Y_CLAMP_FX;
    Sprite2D_Draw(&sprite, mgr->sprite_layer);
    {
        s32 col_pos = 4;
        s32 digit_idx;

        DamagePopup_SplitDigits(mgr, digit_buf, req->amount);
        for (digit_idx = 0; digit_idx < POPUP_DIGIT_SLOTS; digit_idx++) {
            if (digit_buf[digit_idx] != POPUP_DIGIT_NONE) {
                sprite.glyph_id = DamagePopup_GetDigitGlyph(mgr, req, digit_buf[digit_idx]);
                sprite.palette_idx = 0;
                sprite.screen_x = GP5_FX32_FROM_INT(proj_x - POPUP_X_ORIGIN_OFFSET) + (col_pos << 15);
                sprite.screen_y = GP5_FX32_FROM_INT(proj_y);
                if (sprite.screen_y >= POPUP_Y_CLAMP_FX)
                    sprite.screen_y = POPUP_Y_CLAMP_FX;
                sprite.anim_frame = 0;
                Sprite2D_Draw(&sprite, mgr->sprite_layer);
                col_pos++;
            }
        }
    }
}
