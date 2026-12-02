// FUN_020c3864 - readable. matched: src/arm9/FUN_020c3864.c
/* Format text into the global scratch buffer and draw it offset by the canvas origin. */
#include <psz_engine_v3.h>

void TextBoxCanvas_DrawFormatted(TextBoxCanvas *canvas, const void *text, s32 x, s32 y, u32 style)
{
    if (text) {
        Text_FormatScratch(g_TextScratchBuf, text, TEXT_SCRATCH_CAP);
        TextPrinter_DrawOriented(&canvas->printer, x + canvas->origin_x, y + canvas->origin_y,
                                 style, canvas->text_limit, g_TextScratchBuf);
    }
}
