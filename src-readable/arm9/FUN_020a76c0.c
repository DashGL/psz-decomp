// FUN_020a76c0 - readable. matched: src/arm9/FUN_020a76c0.c
/* Plot the active ink color at (pos_x, pos_y) if inside the drawable canvas bounds. */
#include <psz_hud_sys.h>

void DrawCanvas_PlotPixel(DrawCanvas *canvas, int pos_x, int pos_y)
{
    if (DrawCanvas_InBounds(pos_x, pos_y)) {
        u8 color = canvas->ink_color;
        canvas->pixels[pos_x + (pos_y << DRAW_CANVAS_ROW_SHIFT)] = color;
    }
}
