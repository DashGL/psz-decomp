// FUN_020a76e8 - readable. matched: src/arm9/FUN_020a76e8.c
/* Return 1 if (pos_x, pos_y) lies within the active drawing region x=[8,120), y=[0,48). */
#include <psz_hud_sys.h>

int DrawCanvas_InBounds(int pos_x, int pos_y)
{
    if (pos_x < DRAW_CANVAS_MIN_X || pos_x >= DRAW_CANVAS_MAX_X)
        return 0;
    if (pos_y < DRAW_CANVAS_MIN_Y || pos_y >= DRAW_CANVAS_MAX_Y)
        return 0;
    return 1;
}
