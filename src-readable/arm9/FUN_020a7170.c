// FUN_020a7170 - readable. matched: src/arm9/FUN_020a7170.c
/* Convert a 1bpp 128x48 PictoChat slot image into 4bpp 8x8 tiles and DMA-copy it to sub-screen OBJ VRAM. */
#include <psz_ui_v5.h>

void PictoChatBank_UploadPreviewTiles(void *unused_ctx, void *source_img, s32 vram_bank, u32 *tile_buf)
{
    s32 row_idx, col_idx, scan_line;
    u8 *vram_dst;

    for (row_idx = 0; row_idx < PICTOCHAT_CANVAS_TILE_ROWS; row_idx++) {
        for (col_idx = 0; col_idx < PICTOCHAT_CANVAS_TILE_COLS; col_idx++) {
            u32 *tile_dst = tile_buf + (col_idx & 7) * 8 + (col_idx / 8) * 512 + row_idx * 64;
            for (scan_line = 0; scan_line < PICTOCHAT_TILE_LINES; scan_line++) {
                u8 *bit_row = PictoChatSlot_GetRowByte(source_img, col_idx * 8, scan_line + row_idx * 8);
                u32 packed_row = 0;
                if (*bit_row & 0x80u)
                    packed_row |= 0x00000001u;
                if (*bit_row & 0x40u)
                    packed_row |= 0x00000010u;
                if (*bit_row & 0x20u)
                    packed_row |= 0x00000100u;
                if (*bit_row & 0x10u)
                    packed_row |= 0x00001000u;
                if (*bit_row & 0x08u)
                    packed_row |= 0x00010000u;
                if (*bit_row & 0x04u)
                    packed_row |= 0x00100000u;
                if (*bit_row & 0x02u)
                    packed_row |= 0x01000000u;
                if (*bit_row & 0x01u)
                    packed_row |= 0x10000000u;
                tile_dst[scan_line] = packed_row;
            }
        }
    }
    vram_dst = PICTOCHAT_SUB_OBJ_VRAM_BASE;
    vram_dst += (vram_bank << PICTOCHAT_VRAM_BANK_SHIFT) + PICTOCHAT_VRAM_BANK_OFF;
    MI_CpuCopyFast(tile_buf, vram_dst, PICTOCHAT_PREVIEW_BYTES);
}
