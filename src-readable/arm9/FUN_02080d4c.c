// FUN_02080d4c - readable. matched: src/arm9/FUN_02080d4c.c
/* Return the byte address containing pixel (px_x, px_y) in a 128-wide 1bpp canvas. */
#include <psz_status.h>

u8 *CanvasBitmap_GetBytePtr(CanvasBitmap *bitmap, int px_x, int px_y)
{
    return bitmap->pixels + (px_x + px_y * CANVAS_WIDTH) / 8;
}
