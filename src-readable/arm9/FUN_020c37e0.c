// FUN_020c37e0 - readable. matched: src/arm9/FUN_020c37e0.c
/* Resolve glyph advance direction from font orientation metadata and draw a text string. */
#include <psz_engine_v3.h>

void TextPrinter_DrawOriented(TextPrinter *printer, s32 x, s32 y, u32 style, u32 limit, const void *text)
{
    FontResource **font_ref = printer->font_ref;
    GlyphDirection advance;

    ENG3_ZERO_OBJ(&advance, sizeof(advance));
    switch ((*font_ref)->glyph_info->orientation) {
    case 0:
    case 7:
        advance.x = 1;
        break;
    case 1:
    case 2:
        advance.y = 1;
        break;
    case 3:
    case 4:
        advance.x = -1;
        break;
    case 5:
    case 6:
        advance.y = -1;
        break;
    }
    TextPrinter_DrawString(printer, x, y, style, limit, text, advance);
}
