// FUN_020612ac - readable. matched: src/arm9/FUN_020612ac.c
/* Compute the required Multiboot segment buffer length from a ROM file header or cloneboot header. */
#include "psz_nitro_arm_v5.h"

u32 MB_GetSegmentLength(FSFile *file)
{
    u32 rom_hdr[24];
    u32 *hdr_words = 0;
    u32 seg_len = 0;
    u32 saved_pos;
    if (file) {
        FSFileRec *file_rec = N5_FS_FILE_REC(file);
        saved_pos = file_rec->prop.file.pos - file_rec->prop.file.top;
        if (N5_U32(FS_ReadFile(file, rom_hdr, MB_ROM_HEADER_BYTES)) >= MB_ROM_HEADER_BYTES)
            hdr_words = rom_hdr;
        FS_SeekFile(file, saved_pos, FS_SEEK_SET);
    } else
        hdr_words = N5_HW_ROM_HEADER_BUF;
    if (hdr_words) {
        seg_len = hdr_words[11] + MB_SEGMENT_HDR_OVERHEAD + hdr_words[15];
        if (seg_len < MB_MIN_SEGMENT_BUF_BYTES)
            seg_len = MB_MIN_SEGMENT_BUF_BYTES;
    }
    return seg_len;
}
