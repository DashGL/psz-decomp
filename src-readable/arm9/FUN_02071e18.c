// FUN_02071e18 - readable. matched: src/arm9/FUN_02071e18.c
/* Project a damage popup to screen coordinates and submit up to four static digit sprite requests. */
#include <psz_game_v6.h>

void DamagePopup_DrawStaticDigits(G6DamagePopupMgr *mgr, G6DamagePopupEntry *entry)
{
    G6PopupDrawReqStatic draw_req;
    s32 screen_x = 0;
    s32 screen_y = 0;
    s16 digits[G6_DAMAGE_POPUP_DIGIT_COUNT];
    s32 off_x;
    s32 off_y;

    if (!WorldPos_ProjectToScreen(&entry->pos, &screen_x, &screen_y)) {
        s32 drawn_count;
        s32 digit_idx;

        G6_POPUP_DRAW_INIT(&draw_req);
        DamagePopup_SplitDigits(mgr, digits, entry->value);
        drawn_count = 0;
        for (digit_idx = 0; digit_idx < G6_DAMAGE_POPUP_DIGIT_COUNT; digit_idx++) {
            s16 digit_val = digits[digit_idx];
            if (digit_val != -1) {
                off_x = (entry->offset_x + (drawn_count << 3)) << G6_FX32_SHIFT;
                off_y = entry->offset_y << G6_FX32_SHIFT;
                draw_req.glyph_id = DamagePopup_GetDigitGlyph(mgr, entry, digit_val);
                draw_req.pos_x = ((screen_x - 10) << G6_FX32_SHIFT) + off_x;
                draw_req.pos_y = (screen_y << G6_FX32_SHIFT) + off_y;
                if (draw_req.pos_y >= G6_DAMAGE_POPUP_Y_CLAMP_STATIC)
                    draw_req.pos_y = G6_DAMAGE_POPUP_Y_CLAMP_STATIC;
                Sprite2D_SubmitDrawReq(&draw_req, mgr->draw_layer);
                drawn_count++;
            }
        }
    }
}
