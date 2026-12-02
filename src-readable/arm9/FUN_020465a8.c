// FUN_020465a8 - readable. matched: src/arm9/FUN_020465a8.c
/* Bounds-check a compact table header and return a pointer to the indexed fixed-stride record. */
#include <psz_stage_v4.h>

void *CompactTable_GetEntry(CompactTableHdrV4 *hdr, u32 entry_idx)
{
    if (hdr && entry_idx < hdr->entry_count) {
        u32 data_off = hdr->data_offset;
        u32 stride = STAGE_V4_TABLE_STRIDE(hdr, data_off);
        return STAGE_V4_TABLE_ENTRY(hdr, data_off, stride, entry_idx);
    }
    return 0;
}
