// FUN_02079160 - readable. matched: src/arm9/FUN_02079160.c
/* Format a multi-digit HUD counter and submit one 2D sprite draw request per visible digit. */
#include <psz_game_v6.h>

void HudNumber_DrawCounter(s32 hud_ctx, s32 *origin_xy, u16 font_style, s32 digit_count,
                           s32 display_value, s32 draw_layer, s32 glyph_base, s32 char_pitch, s32 format_flags)
{
    s32 target_layer = draw_layer;
    s32 step_pitch;
    s16 digit_buf[G6_HUD_NUMBER_MAX_DIGITS];
    G6PopupDrawReq draw_req;

    if (draw_layer == -1) {
        step_pitch = (font_style >= 2) ? 8 : 7;
        target_layer = HudNumber_GetDefaultLayer(hud_ctx, font_style);
    } else
        step_pitch = char_pitch;
    HudNumber_SplitDigits(hud_ctx, digit_buf, display_value, format_flags);
    {
        s32 col_idx = 0;
        s32 digit_idx;

        HudDraw_Begin();
        for (digit_idx = G6_HUD_NUMBER_MAX_DIGITS - digit_count;
             digit_idx < G6_HUD_NUMBER_MAX_DIGITS;
             col_idx++, digit_idx++) {
            s16 digit_val = digit_buf[digit_idx];
            if (digit_val != -1) {
                draw_req.glyph_id = 0;
                draw_req.palette = 0;
                draw_req.alpha = 0;
                if (glyph_base == -1)
                    draw_req.glyph_id = HudNumber_GetGlyph(hud_ctx, digit_val, font_style);
                else
                    draw_req.glyph_id = G6_AS_U16(glyph_base + digit_val);
                draw_req.pos_x = origin_xy[0] + ((col_idx * step_pitch) << G6_FX32_SHIFT);
                draw_req.pos_y = origin_xy[1];
                Sprite2D_SubmitDrawReq(&draw_req, target_layer);
            }
        }
        HudDraw_End();
    }
}
