// FUN_020c3924 - readable. matched: src/arm9/FUN_020c3924.c
/* Construct a TextCanvas by installing its vtable and zeroing its three state words. */
#include <psz_engine.h>

TextCanvas *TextCanvas_Init(TextCanvas *canvas)
{
    canvas->vtable = ENGINE_VTABLE_PTR(g_TextCanvasVtable);
    canvas->field_04 = 0;
    canvas->field_08 = 0;
    canvas->field_0c = 0;
    return canvas;
}
