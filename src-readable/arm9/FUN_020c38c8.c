// FUN_020c38c8 - readable. matched: src/arm9/FUN_020c38c8.c
/* Calculate the number of 8-pixel character tiles spanned by a pixel range from origin_px. */
#include <psz_engine_v3.h>

s32 TextBox_CalcTileSpan(u32 ctx, s32 pixel_span, s32 origin_px)
{
    s32 total_px = ENG3_TILE_ALIGN_ADD(pixel_span, origin_px);
    s32 tile_count = total_px / TEXT_TILE_SIZE;

    if (total_px % TEXT_TILE_SIZE)
        tile_count++;
    return tile_count;
}
