// FUN_02015140 - readable. matched: src/arm9/FUN_02015140.c
/* Flush DCache and upload BG extended palette data to Main or Sub ExtPltt VRAM with optional index remap. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dLoadBGExtPltt(s32 bg_screen, const NnsV4G2dPlttLoadInfo *pltt_data, const NnsV4G2dPlttCompInfo *comp_info)
{
    const u8 *src_ptr;
    u32 vram_ofs = SDK_V4_U32(bg_screen) * NNS_V4_G2D_EXT_PLTT_SLOT_STRIDE;
    NnsV4VoidFn begin_fn;
    NnsV4VoidFn end_fn;
    NnsV4PlttLoadFn load_fn;

    NITRO_V4_DcFlushRangeU32(pltt_data->raw_data, pltt_data->byte_size);

    if (bg_screen <= 3) {
        begin_fn = NITRO_V4_GxBeginLoadBgExtPltt;
        load_fn = NITRO_V4_GxLoadBgExtPltt;
        end_fn = NITRO_V4_GxEndLoadBgExtPltt;
    } else {
        begin_fn = NITRO_V4_GxBeginLoadSubBgExtPlt;
        load_fn = NITRO_V4_GxLoadSubBgExtPltt;
        end_fn = NITRO_V4_GxEndLoadSubBgExtPltt;
        vram_ofs -= NNS_V4_G2D_EXT_PLTT_SUB_OFFSET;
    }

    if (comp_info) {
        s32 pltt_idx, pltt_count;
        u16 dst_slot;
        u32 pltt_stride;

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
            dst_slot = comp_info->pltt_idx_tbl[pltt_idx];
            src_ptr = pltt_data->raw_data;
            begin_fn();
            load_fn(src_ptr + pltt_stride * pltt_idx, vram_ofs + pltt_stride * dst_slot, pltt_stride);
            end_fn();
        }
    } else {
        begin_fn();
        load_fn(pltt_data->raw_data, vram_ofs, pltt_data->byte_size);
        end_fn();
    }
}
