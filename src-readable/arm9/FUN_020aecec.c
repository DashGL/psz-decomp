// FUN_020aecec - readable. matched: src/arm9/FUN_020aecec.c
//
// Renders a friend card's online badge, optional room/party status marker,
// and bit-packed MM/DD/20YY timestamp glyphs onto the given UI renderer.

#include "psz_game_v10.h"

void FriendCard_DrawStatusAndDate(G10FriendCardPanel *panel, void *renderer,
                                  G10FriendCardData *card, int *status)
{
    int year, month, day, has_date;
    u16 packed;

    if (!card)
        return;
    {
        G10UiIconSprite badge;

        G10_ICON_ZERO(&badge);
        G10_IconApplyDefaults(&badge);
        badge.x = (panel->origin_x + 5) << 12;
        badge.y = (panel->origin_y + 6) << 12;
        if (card->online_flag)
            badge.glyph = 0;
        else
            badge.glyph = 20;
        G10_IconDraw(&badge, renderer);
    }
    if (status[0]) {
        G10UiIconSprite mark;
        int show = 1;

        G10_ICON_ZERO(&mark);
        G10_IconApplyDefaults(&mark);
        switch (status[0]) {
        case 1:
            mark.glyph = 6;
            break;
        case 2:
            mark.glyph = 4;
            break;
        case 3:
            mark.glyph = 5;
            break;
        case 4:
            if (status[1] > 0)
                mark.glyph = G10_VOL_STATUS_AT(status, 1);
            else
                mark.glyph = 5;
            break;
        case 5:
            show = 0;
            break;
        default:
            mark.glyph = 6;
            break;
        }
        if (show == 1) {
            mark.x = (panel->origin_x + 25) << 12;
            mark.y = (panel->origin_y + 6) << 12;
            G10_IconDraw(&mark, renderer);
        }
    }
    year = 0;
    month = 0;
    day = 0;
    packed = card->packed_date;
    if (packed == 0)
        has_date = 0;
    else {
        year = (packed >> 9) & 0x7f;
        month = (packed >> 5) & 0xf;
        day = packed & 0x1f;
        has_date = 1;
    }
    if (!has_date)
        return;
    {
        G10UiIconSprite glyph;

        G10_ICON_ZERO(&glyph);
        G10_IconApplyDefaults(&glyph);
        glyph.y = (panel->origin_y + 15) << 12;
        if (month >= 1 && month <= 12) {
            glyph.x = (panel->origin_x + 44) << 12;
            glyph.glyph = month / 10 + G10_GLYPH_DIGIT_BASE;
            G10_IconDraw(&glyph, renderer);
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = month % 10 + G10_GLYPH_DIGIT_BASE;
            G10_IconDraw(&glyph, renderer);
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = G10_GLYPH_SLASH;
            G10_IconDraw(&glyph, renderer);
        }
        if (day >= 0 && day < 100) {
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = day / 10 + G10_GLYPH_DIGIT_BASE;
            G10_IconDraw(&glyph, renderer);
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = day % 10 + G10_GLYPH_DIGIT_BASE;
            G10_IconDraw(&glyph, renderer);
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = G10_GLYPH_SLASH;
            G10_IconDraw(&glyph, renderer);
        }
        if (year >= 0) {
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = 9;
            G10_IconDraw(&glyph, renderer);
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = G10_GLYPH_DIGIT_BASE;
            G10_IconDraw(&glyph, renderer);
            year %= 100;
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = year / 10 + G10_GLYPH_DIGIT_BASE;
            G10_IconDraw(&glyph, renderer);
            glyph.x += G10_GLYPH_STEP_X;
            glyph.glyph = year % 10 + G10_GLYPH_DIGIT_BASE;
            G10_IconDraw(&glyph, renderer);
        }
    }
}
