// FUN_020156a4 - readable. matched: src/arm9/FUN_020156a4.c
/* Flush DCache and transfer BG character tile data to Main or Sub BG VRAM via DMA or CPU copy. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dLoadBGCharData(s32 bg_screen, NnsV4G2dBgCharData *char_data, NnsV4G2dBgCharPos *char_pos)
{
    u32 byte_ofs = 0, tile_count, src_addr, byte_size, char_bank, vram_base, dma_ch;

    if (char_pos) {
        tile_count = SDK_V4_U32(char_pos->width) * char_pos->height;
        byte_ofs = tile_count * (char_data->pixel_fmt == NNS_V4_G2D_BG_FMT_8BPP ? 64 : 32);
    }
    NITRO_V4_DcFlushRangeU32(char_data->raw_data, char_data->byte_size);
    char_bank = (*g_NnsV4G2dBgCntRegs[bg_screen] & GX_BGCNT_CHAR_BASE_MASK) >> GX_BGCNT_CHAR_BASE_SHIFT;
    byte_size = char_data->byte_size;
    src_addr = char_data->raw_data;
    if (bg_screen > 3)
        vram_base = GX_VRAM_BG_SUB_BASE;
    else
        vram_base = GX_VRAM_BG_MAIN_BASE +
            (((GX_REG_DISPCNT & GX_DISPCNT_CHAR_BASE_MASK) >> GX_DISPCNT_CHAR_BASE_SHIFT) << 16);
    vram_base = (char_bank << 14) + vram_base;
    dma_ch = g_NnsV4G2dBgDmaNo;
    if (dma_ch != NNS_V4_G2D_DMA_NONE)
        NITRO_V4_MiDmaCopy16(dma_ch, src_addr, vram_base + byte_ofs, byte_size);
    else
        NNS_V4_MI_COPY16(src_addr, vram_base + byte_ofs, byte_size);
}
