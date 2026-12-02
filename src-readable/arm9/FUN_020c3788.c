// FUN_020c3788 - readable. matched: src/arm9/FUN_020c3788.c
/* Widen an 8-bit control-1-terminated string into the UTF-16LE staging buffer and draw it. */
#include <psz_engine.h>

void TextLayer_DrawControlStr(TextLayer *layer, const s8 *text, s32 pos_x, s32 pos_y, u32 color)
{
    if (text) {
        s16 *dst = g_TextWidenBuf;
        s16 *limit = g_TextWidenBufEnd;

        while (dst < limit) {
            s32 ch = *text;

            if (ch == TEXT_CTRL_END || ch == 0)
                break;
            *dst = ch;
            text++;
            dst++;
        }
        *dst = 0;
        TextLayer_DrawWstr(layer->canvas, pos_x + layer->origin_x, pos_y + layer->origin_y,
                           color, layer->style_flags, g_TextWidenBuf);
    }
}
