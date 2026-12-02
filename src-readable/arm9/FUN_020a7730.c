// FUN_020a7730 - readable. matched: src/arm9/FUN_020a7730.c
/* Erase a 3x3 pixel neighborhood on a drawing canvas if the canvas pointer is non-null. */
#include <psz_hud_sys.h>

void DrawCanvas_SafeEraseBrush3x3(DrawCanvas *canvas, int pos_x, int pos_y)
{
    if (canvas)
        DrawCanvas_EraseBrush3x3(canvas, pos_x, pos_y);
}
