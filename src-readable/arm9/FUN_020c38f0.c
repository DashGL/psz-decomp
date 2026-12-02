// FUN_020c38f0 - readable. matched: src/arm9/FUN_020c38f0.c
/* Clear a TextBoxCanvas surface using its virtual clear_surface method. */
#include <psz_engine_v3.h>

void TextBoxCanvas_ClearSurface(TextBoxCanvas *canvas, u32 fill_color)
{
    canvas->vtbl->clear_surface(canvas->surface_work, fill_color);
}
