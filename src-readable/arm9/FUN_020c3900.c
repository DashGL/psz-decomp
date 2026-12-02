// FUN_020c3900 - readable. matched: src/arm9/FUN_020c3900.c
/* Clear a rectangular subregion of a TextBoxCanvas surface to color index 0. */
#include <psz_engine_v3.h>

void TextBoxCanvas_FillSurfaceRect(TextBoxCanvas *canvas, u32 x, u32 y, u32 width, u32 height)
{
    canvas->vtbl->fill_rect(canvas->surface_work, 0, x, y, width, height);
}
