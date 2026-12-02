// FUN_02080d20 - readable. matched: src/arm9/FUN_02080d20.c
/* Copy a 772-byte CanvasBitmap from src_bitmap into dst_bitmap. */
#include <psz_status.h>

void CanvasBitmap_Copy(CanvasBitmap *dst_bitmap, const CanvasBitmap *src_bitmap)
{
    MI_CpuCopyFast(src_bitmap, dst_bitmap, CANVAS_BITMAP_BYTES);
}
