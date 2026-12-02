// FUN_02072020 - readable. matched: src/arm9/FUN_02072020.c
/* Project and draw a vertical-offset popup's digits followed by its trailing suffix glyph. */
#include <psz_gameplay_v5.h>

void DamagePopup_DrawExpDigits(DamagePopupMgr *mgr, PopupRequest *req)
{
    PopupDrawSprite sprite;
    s32 proj_x = 0;
    s32 proj_y = 0;
    s16 digit_buf[POPUP_DIGIT_SLOTS];

    if (ScreenProj_WorldToScreen(&req->pos, &proj_x, &proj_y))
        return;
    GP5_POPUP_DRAW_INIT(&sprite);
    DamagePopup_SplitDigits(mgr, digit_buf, req->amount);
    {
        s32 digit_idx;
        s32 col_pos = 0;
        s32 y_bias = 0;

        for (digit_idx = 0; digit_idx < POPUP_DIGIT_SLOTS; digit_idx++) {
            if (digit_buf[digit_idx] != POPUP_DIGIT_NONE) {
                y_bias = req->y_offset;
                sprite.glyph_id = DamagePopup_GetDigitGlyph(mgr, req, digit_buf[digit_idx]);
                sprite.screen_x = GP5_FX32_FROM_INT((GP5_VOL_LOAD_S32(proj_x) - POPUP_X_ORIGIN_OFFSET) +
                                                    POPUP_DIGIT_STEP_X * col_pos);
                sprite.screen_y = GP5_FX32_FROM_INT(proj_y + y_bias);
                if (sprite.screen_y >= POPUP_Y_CLAMP_FX)
                    sprite.screen_y = POPUP_Y_CLAMP_FX;
                Sprite2D_Draw(&sprite, mgr->sprite_layer);
                col_pos++;
            }
        }
        sprite.glyph_id = POPUP_GLYPH_EXP_SUFFIX;
        sprite.screen_x = GP5_FX32_FROM_INT(proj_x - POPUP_X_ORIGIN_OFFSET + POPUP_SUFFIX_STEP_X * col_pos);
        sprite.screen_y = GP5_FX32_FROM_INT(proj_y + y_bias);
        if (sprite.screen_y >= POPUP_Y_CLAMP_FX)
            sprite.screen_y = POPUP_Y_CLAMP_FX;
        Sprite2D_Draw(&sprite, mgr->sprite_layer);
    }
}
