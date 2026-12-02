// FUN_02071d68 - readable. matched: src/arm9/FUN_02071d68.c
/* Project a damage popup to screen coordinates and submit up to four fading digit sprite requests. */
#include <psz_game_v6.h>

void DamagePopup_DrawAnimatedDigits(G6DamagePopupMgr *mgr, G6DamagePopupEntry *entry)
{
    s32 screen_x = 0;
    s32 screen_y = 0;
    s16 digits[G6_DAMAGE_POPUP_DIGIT_COUNT];
    G6PopupDrawReq draw_req;

    if (WorldPos_ProjectToScreen(&entry->pos, &screen_x, &screen_y))
        return;
    DamagePopup_SplitDigits(mgr, digits, entry->value);
    {
        s32 drawn_count = 0;
        s32 digit_idx;

        for (digit_idx = 0; digit_idx < G6_DAMAGE_POPUP_DIGIT_COUNT; digit_idx++) {
            if (digits[digit_idx] != -1) {
                s32 off_x = (entry->offset_x + (drawn_count << 3)) << G6_FX32_SHIFT;
                s32 off_y = entry->offset_y << G6_FX32_SHIFT;

                G6_POPUP_DRAW_INIT(&draw_req);
                draw_req.glyph_id = DamagePopup_GetDigitGlyph(mgr, entry, digits[digit_idx]);
                draw_req.pos_x = ((screen_x - 10) << G6_FX32_SHIFT) + off_x;
                draw_req.pos_y = (screen_y << G6_FX32_SHIFT) + off_y;
                draw_req.alpha = G6_AS_U16(G6_DAMAGE_POPUP_DEFAULT_TIMER - entry->timer);
                if (draw_req.pos_y >= G6_DAMAGE_POPUP_Y_CLAMP)
                    draw_req.pos_y = G6_DAMAGE_POPUP_Y_CLAMP;
                Sprite2D_SubmitDrawReq(&draw_req, mgr->draw_layer);
                drawn_count++;
            }
        }
    }
}
