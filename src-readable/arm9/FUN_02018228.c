// FUN_02018228 - readable. matched: src/arm9/FUN_02018228.c
/* Draw one line of text onto a char canvas along direction (dx, dy) until NUL or newline. */
#include "psz_sdk_arm_v4.h"

void NNSi_G2dTextCanvasDrawStringLine(NnsV4G2dTextCanvas *canvas, s32 pos_x, s32 pos_y,
                                      void *color_arg, const void *text, void **next_line,
                                      NnsV4G2dTextDir dir)
{
    s32 h_space = canvas->h_space;
    NnsV4G2dFont *font_ptr = canvas->font;
    const void *cursor = text;
    s32 (*read_char)(const void **) = font_ptr->get_char;
    s32 glyph_code = read_char(&cursor);

    while (glyph_code) {
        if (glyph_code == NNS_V4_G2D_TEXT_NEWLINE)
            break;
        s32 step = NNS_V4_G2dCharCanvasDrawGlyph(canvas->char_canvas, font_ptr,
                                                 pos_x, pos_y, SDK_V4_S32(color_arg), glyph_code) + h_space;
        pos_x += step * dir.dx;
        pos_y += step * dir.dy;
        glyph_code = read_char(&cursor);
    }
    if (next_line)
        *next_line = (glyph_code == NNS_V4_G2D_TEXT_NEWLINE) ? SDK_V4_PTR(cursor) : 0;
}
