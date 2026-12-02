// FUN_020a7704 - readable. matched: src/arm9/FUN_020a7704.c
/* Erase a single pixel on a drawing canvas if the canvas pointer is non-null. */
#include <psz_hud_sys.h>

void DrawCanvas_SafeErasePixel(DrawCanvas *canvas, int pos_x, int pos_y)
{
    if (canvas)
        DrawCanvas_ErasePixel(canvas, pos_x, pos_y);
}
