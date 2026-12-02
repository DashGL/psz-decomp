// FUN_020a76b4 - readable. matched: src/arm9/FUN_020a76b4.c
/* Plot a single pixel on a drawing canvas if the canvas pointer is non-null. */
#include <psz_hud_sys.h>

void DrawCanvas_SafePlotPixel(DrawCanvas *canvas, int pos_x, int pos_y)
{
    if (canvas)
        DrawCanvas_PlotPixel(canvas, pos_x, pos_y);
}
