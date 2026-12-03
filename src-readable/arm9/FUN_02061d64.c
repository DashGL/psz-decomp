// FUN_02061d64 - readable. matched: src/arm9/FUN_02061d64.c
/* Resolve a Multiboot block index to its segment index, ROM offset, load address, and byte size. */
#include "psz_nitro_arm_v5.h"

s32 MBi_GetBlockInfo(MBBlockInfo *out, const MBBlockInfoTable *table, u32 block_index, const MBSegmentHeader *hdr)
{
    s8 seg_idx;
    u32 byte_off;
    const MBSegmentDesc *seg_desc;
    if (block_index >= table->total_block_num)
        return 0;
    for (seg_idx = MB_SEGMENT_COUNT - 1; seg_idx >= 0; seg_idx--) {
        if (block_index >= table->seg_head_no[seg_idx])
            break;
    }
    if (seg_idx < 0)
        return 0;
    {
        u32 rel_block = block_index - table->seg_head_no[seg_idx];
        u32 remain_bytes;
        byte_off = rel_block * g_MbParentWork->block_size;
        seg_desc = &hdr->segs[seg_idx];
        remain_bytes = seg_desc->size - byte_off;
        out->size = remain_bytes;
        if (remain_bytes > g_MbParentWork->block_size)
            out->size = g_MbParentWork->block_size;
        out->load_addr = byte_off + table->seg_src_offset[seg_idx];
        out->segment_src_offset = byte_off + seg_desc->rom_offset;
        out->segment_no = seg_idx;
    }
    return 1;
}
