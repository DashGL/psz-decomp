// FUN_02016e2c - readable. matched: src/arm9/FUN_02016e2c.c
/* Compute total pixel height of a newline-delimited string for the given font and line spacing. */
#include <psz_sdk_arm_v2.h>

s32 NNS_G2dTextCanvasGetTextHeight(NnsV2G2dFont *font, s32 line_gap, const void *text_str)
{
    s32 line_count;
    NnsV2G2dReadCharFn read_char;
    const void *str_cursor = text_str;
    NnsV2G2dTextRect unused_rect = {0, 0};

    read_char = font->cb_read_char;
    line_count = 1;
    for (s32 ch = read_char(&str_cursor); ch; ch = read_char(&str_cursor)) {
        if (ch == NNS_G2D_CHAR_NEWLINE)
            line_count++;
    }
    return line_count * (line_gap + font->info->line_feed) - line_gap;
}
