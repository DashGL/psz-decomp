// FUN_02080d10 - readable. matched: src/arm9/FUN_02080d10.c
/* Zero-fill a 772-byte CanvasBitmap buffer. */
#include <psz_status.h>

void CanvasBitmap_Clear(CanvasBitmap *bitmap)
{
    MI_CpuFill8(bitmap, 0, CANVAS_BITMAP_BYTES);
}
