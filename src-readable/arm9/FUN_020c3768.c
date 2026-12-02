// FUN_020c3768 - readable. matched: src/arm9/FUN_020c3768.c
/* Replace ASCII spaces with fullwidth spaces in place and measure wrapped line count. */
#include <psz_engine_v3.h>

s32 WideText_ExpandSpacesAndMeasure(u16 *text)
{
    u16 *cursor = text;

    while (*cursor) {
        if (*cursor == ASCII_SPACE_CHAR)
            *cursor = FULLWIDTH_SPACE_CHAR;
        cursor++;
    }
    return WideText_MeasureWrapped(text, WIDE_TEXT_MAX_COLS);
}
