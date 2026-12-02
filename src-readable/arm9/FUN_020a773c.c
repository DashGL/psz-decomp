// FUN_020a773c - readable. matched: src/arm9/FUN_020a773c.c
/* Erase all in-bounds pixels within the 3x3 square centered at (pos_x, pos_y). */
#include <psz_hud_sys.h>

void DrawCanvas_EraseBrush3x3(DrawCanvas *canvas, int pos_x, int pos_y)
{
    int cell_y;
    int cell_x;

    for (cell_y = pos_y - 1; cell_y <= pos_y + 1; cell_y++) {
        for (cell_x = pos_x - 1; cell_x <= pos_x + 1; cell_x++) {
            if (DrawCanvas_InBounds(cell_x, cell_y))
                canvas->pixels[DrawCanvas_CellIdx(cell_x, cell_y)] = 0;
        }
    }
}
