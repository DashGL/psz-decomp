// FUN_020a5cdc - readable. matched: src/arm9/FUN_020a5cdc.c
/* Pack the 128x48 PictoChat pixel mask into 4bpp 8x8 tiles and upload the tile buffer to VRAM. */
#include <psz_ui_v5.h>

void PictoChatCanvas_UploadTiles(PictoChatCanvas *canvas)
{
    s32 row_idx, col_idx, scan_line;

    for (row_idx = 0; row_idx < PICTOCHAT_CANVAS_TILE_ROWS; row_idx++) {
        for (col_idx = 0; col_idx < PICTOCHAT_CANVAS_TILE_COLS; col_idx++) {
            u32 *tile_dst = canvas->tile_buf + (col_idx & 7) * 8 + (col_idx / 8) * 512 + row_idx * 64;
            for (scan_line = 0; scan_line < PICTOCHAT_TILE_LINES; scan_line++) {
                u32 packed_row;
                u8 *src_px = &canvas->pixel_mask[(scan_line + row_idx * 8) * PICTOCHAT_CANVAS_STRIDE + col_idx * 8];
                packed_row = 0;
                if (src_px[0])
                    packed_row |= 1u;
                if (src_px[1])
                    packed_row |= 0x10u;
                if (src_px[2])
                    packed_row |= 0x100u;
                if (src_px[3])
                    packed_row |= 0x1000u;
                if (src_px[4])
                    packed_row |= 0x10000u;
                if (src_px[5])
                    packed_row |= 0x100000u;
                if (src_px[6])
                    packed_row |= 0x1000000u;
                if (src_px[7])
                    packed_row |= 0x10000000u;
                tile_dst[scan_line] = packed_row;
            }
        }
    }
    GxTex_UploadRegion(PICTOCHAT_VRAM_UPLOAD_MODE, PICTOCHAT_VRAM_UPLOAD_OFF, canvas->tile_buf, PICTOCHAT_VRAM_UPLOAD_BYTES);
    canvas->uploaded_flag = 1;
}
