// FUN_020a7790 - readable. matched: src/arm9/FUN_020a7790.c
/* Paint all in-bounds pixels in the 2x2 square starting at (pos_x, pos_y) with ink color. */
#include <psz_hud_sys.h>

void DrawCanvas_PaintBrush2x2(DrawCanvas *canvas, int pos_x, int pos_y)
{
    int cell_y;
    int cell_x;

    for (cell_y = pos_y; cell_y <= pos_y + 1; cell_y++) {
        for (cell_x = pos_x; cell_x <= pos_x + 1; cell_x++) {
            if (DrawCanvas_InBounds(cell_x, cell_y)) {
                u8 color = canvas->ink_color;
                canvas->pixels[DrawCanvas_CellIdx(cell_x, cell_y)] = color;
            }
        }
    }
}
