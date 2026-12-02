// FUN_020a7784 - readable. matched: src/arm9/FUN_020a7784.c
/* Paint a 2x2 brush stamp on a drawing canvas if the canvas pointer is non-null. */
#include <psz_hud_sys.h>

void DrawCanvas_SafePaintBrush2x2(DrawCanvas *canvas, int pos_x, int pos_y)
{
    if (canvas)
        DrawCanvas_PaintBrush2x2(canvas, pos_x, pos_y);
}
