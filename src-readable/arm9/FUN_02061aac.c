// FUN_02061aac - readable. matched: src/arm9/FUN_02061aac.c
/* Populate a Multiboot segment buffer from a ROM header: entry points, 3 segments, and 0x88B ext. */
#include "psz_nitro_arm_v3.h"

void MBi_BuildSegmentTable(MBSegmentBuffer *seg_buf, const MBRomHeaderSrc *rom_hdr)
{
    s32 load_cursor = HW_MB_ARM9_LIMIT;
    const u32 *seg_type_ptr = g_MbSegmentTypes;
    MBSegmentDesc *dst_seg = seg_buf->segs;
    s32 idx;

    seg_buf->rom_arm9_entry = rom_hdr->arm9_entry;
    seg_buf->rom_arm7_entry = rom_hdr->arm7_entry;
    for (idx = 0; idx < MB_SEGMENT_COUNT; idx++, dst_seg++, seg_type_ptr++)
        MBi_ReadSegmentEntry(rom_hdr, seg_type_ptr, dst_seg, &load_cursor);
    MI_CpuCopy8(rom_hdr->rom_header_ext, seg_buf->rom_header_copy, MB_ROM_HEADER_COPY_SIZE);
}
