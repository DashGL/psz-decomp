// FUN_0200eef8 - readable. matched: src/arm9/FUN_0200eef8.c
/* Read a byte range from a file inside the current SDAT sound archive in load-block-sized chunks. */
#include "psz_sdk_arm_v4.h"

s32 NNS_SndArcReadFile(u32 file_id, u8 *dst_buf, s32 byte_count, u32 file_ofs)
{
    NnsV4SndArc *arc = g_NnsV4SndCurArc;
    NnsV4SndArcFatBlock *fat_blk = arc->fat;
    NnsV4SndArcFatEntry *fat_entry;
    s32 total_read;
    s32 block_limit;

    if (file_id >= fat_blk->count)
        return -1;
    block_limit = SDK_V4_S32(arc->load_block_size);
    fat_entry = &fat_blk->files[file_id];
    if (!block_limit)
        block_limit = byte_count;
    for (total_read = 0; total_read < byte_count; ) {
        s32 read_len = byte_count - total_read;
        u32 remaining;
        s32 bytes_read;

        if (read_len > block_limit)
            read_len = block_limit;
        remaining = fat_entry->file_size - file_ofs;
        if (SDK_V4_U32(read_len) > remaining)
            read_len = remaining;
        if (!read_len)
            break;
        if (!NITRO_V4_FsSeekFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF),
                                 fat_entry->file_offset + file_ofs, 0))
            return -1;
        bytes_read = NITRO_V4_FsReadFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF),
                                         dst_buf, read_len);
        if (bytes_read < 0)
            return bytes_read;
        total_read += bytes_read;
        file_ofs += bytes_read;
        dst_buf += bytes_read;
    }
    return total_read;
}
