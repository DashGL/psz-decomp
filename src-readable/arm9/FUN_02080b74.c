// FUN_02080b74 - readable. matched: src/arm9/FUN_02080b74.c
/* Expand a 1bpp 128x48 canvas bitmap into 2bpp packed pixel output. */
#include <psz_status.h>

void CanvasBitmap_Expand2Bpp(const u8 *src_bits, u8 *dst_2bpp)
{
    CanvasBitmap_Expand1BppTo2Bpp(src_bits, dst_2bpp);
}
