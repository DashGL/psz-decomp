// FUN_020a7710 - readable. matched: src/arm9/FUN_020a7710.c
/* Clear the pixel at (pos_x, pos_y) to zero if inside the drawable canvas bounds. */
#include <psz_hud_sys.h>

void DrawCanvas_ErasePixel(DrawCanvas *canvas, int pos_x, int pos_y)
{
    if (DrawCanvas_InBounds(pos_x, pos_y))
        canvas->pixels[pos_x + (pos_y << DRAW_CANVAS_ROW_SHIFT)] = 0;
}
