// FUN_02015270 - readable. matched: src/arm9/FUN_02015270.c
/* Flush DCache and transfer BG palette data to Main or Sub BG palette RAM with optional compression map. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dLoadBGPltt(s32 bg_screen, NnsV4G2dPlttLoadInfo *pltt_data, NnsV4G2dPlttCompInfo *comp_info)
{
    s32 pltt_count, pltt_idx;
    u32 pltt_stride, dst_base;

    NITRO_V4_DcFlushRangeU32(pltt_data->raw_data, pltt_data->byte_size);
    if (bg_screen <= 3)
        dst_base = GX_V4_BG_PLTT_MAIN_BASE;
    else
        dst_base = GX_V4_BG_PLTT_SUB_BASE;
    if (comp_info) {
        switch (pltt_data->fmt) {
        case NNS_V4_G2D_PLTT_FMT_16:
            pltt_stride = NNS_V4_G2D_PLTT_STRIDE_16;
            break;
        case NNS_V4_G2D_PLTT_FMT_256:
            pltt_stride = NNS_V4_G2D_PLTT_STRIDE_256;
            break;
        default:
            pltt_stride = 0;
            break;
        }
        pltt_count = comp_info->num_palette;
        for (pltt_idx = 0; pltt_idx < pltt_count; pltt_idx++) {
            u32 src_base = SDK_V4_U32(pltt_data->raw_data);
            u32 src_ofs = pltt_stride * pltt_idx;
            u32 dst_ofs = pltt_stride * comp_info->pltt_idx_tbl[pltt_idx];
            u32 dma_ch = g_NnsV4G2dBgDmaNo;
            if (dma_ch != NNS_V4_G2D_DMA_NONE)
                NITRO_V4_MiDmaCopy16(dma_ch, src_base + src_ofs, dst_base + dst_ofs, pltt_stride);
            else
                NNS_V4_MI_COPY16(src_base + src_ofs, dst_base + dst_ofs, pltt_stride);
        }
    } else {
        u32 byte_size = pltt_data->byte_size;
        u32 src_base = SDK_V4_U32(pltt_data->raw_data);
        u32 dma_ch = g_NnsV4G2dBgDmaNo;
        if (dma_ch != NNS_V4_G2D_DMA_NONE)
            NITRO_V4_MiDmaCopy16(dma_ch, src_base, dst_base, byte_size);
        else
            NNS_V4_MI_COPY16(src_base, dst_base, byte_size);
    }
}
