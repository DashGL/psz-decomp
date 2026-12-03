// FUN_02061c98 - readable. matched: src/arm9/FUN_02061c98.c
/* Populate the 3-segment Multiboot block-offset table after validating each segment's load range. */
#include "psz_nitro_arm_v5.h"

s32 MBi_MakeBlockInfoTable(MBBlockInfoTable *table, const MBSegmentHeader *hdr)
{
    u16 *head_nos = table->seg_head_no;
    u8 seg_idx;
    u32 cur_off = 0;
    if (!hdr)
        return 0;
    for (seg_idx = 0; seg_idx < MB_SEGMENT_COUNT; seg_idx++) {
        table->seg_src_offset[seg_idx] = cur_off;
        cur_off += hdr->segs[seg_idx].size;
    }
    *head_nos = 0;
    for (seg_idx = 0; seg_idx < MB_SEGMENT_COUNT; seg_idx++) {
        const MBSegmentDesc *seg_desc = &hdr->segs[seg_idx];
        s32 blk_size = N5_S32(g_MbParentWork->block_size);
        s32 seg_bytes = N5_S32(seg_desc->size);
        u16 next_head = head_nos[seg_idx] + N5_U16(udiv_mod_helper((seg_bytes + blk_size) - 1, blk_size));
        if (!MBi_CheckSegmentAddr(seg_idx, seg_desc->load_addr, seg_bytes))
            return 0;
        if (seg_idx < MB_SEGMENT_COUNT - 1)
            head_nos[seg_idx + 1] = next_head;
        else
            table->total_block_num = next_head;
    }
    return 1;
}
