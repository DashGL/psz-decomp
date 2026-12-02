// FUN_020ae5a8 - readable. matched: src/arm9/FUN_020ae5a8.c
/* Count the number of lines in a bounded text string, returning zero for a null pointer. */
#include <psz_ui_v3.h>

u32 TextLayout_CountLines(const s8 *text)
{
    u32 line_count = 0;

    if (text) {
        u32 scan_len = TextStr_BoundedLen(UiV3_AsCStr(text), TEXT_LAYOUT_SCAN_MAX);
        u32 pos;

        for (pos = 0; pos < scan_len; pos++)
            if (text[pos] == TEXT_LAYOUT_CHAR_NEWLINE)
                line_count++;
        line_count++;
    }
    return line_count;
}
