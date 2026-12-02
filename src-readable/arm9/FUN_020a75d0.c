// FUN_020a75d0 - readable. matched: src/arm9/FUN_020a75d0.c
/* Clear all 6144 bytes (128x48 pixels) of a visual-chat drawing canvas buffer. */
#include <psz_hud_sys.h>

void DrawCanvas_Clear(DrawCanvas *canvas)
{
    MI_CpuFill8(canvas->pixels, 0, DRAW_CANVAS_BUFFER_BYTES);
}
