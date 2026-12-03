// FUN_020589d0 - readable. matched: src/arm9/FUN_020589d0.c
/* Read the next NitroFS FNT directory or file entry from the ROM stream and advance the cursor. */
#include "psz_arm_tail_v1.h"

int FSi_ReadDirEntry(At1FsDirCursor *cursor)
{
    At1FsDirEntry *entry = cursor->out_entry;
    int read_ctx[2];
    u8 hdr_byte;
    int err;

    read_ctx[0] = cursor->archive;
    read_ctx[1] = cursor->cur_pos;
    err = FSi_ReadRomBytes(read_ctx, &hdr_byte, 1);
    if (err)
        return err;
    entry->name_len = hdr_byte & FS_DIR_ENTRY_LEN_MASK;
    entry->is_directory = (AT1_INT(hdr_byte) >> FS_DIR_ENTRY_IS_DIR_SHIFT) & 1;
    if (!entry->name_len)
        return 1;
    if (!cursor->skip_name) {
        err = FSi_ReadRomBytes(read_ctx, entry->name, entry->name_len);
        if (err)
            return err;
        entry->name[entry->name_len] = 0;
    } else
        read_ctx[1] += entry->name_len;
    if (entry->is_directory) {
        u16 dir_id;
        err = FSi_ReadRomBytes(read_ctx, &dir_id, 2);
        if (err)
            return err;
        entry->archive = cursor->archive;
        entry->dir_id = dir_id & FS_DIR_ID_MASK;
        entry->file_id_hi = 0;
        entry->pos = 0;
    } else {
        entry->archive = cursor->archive;
        *AT1_S32_PTR(&entry->dir_id) = cursor->cur_file_id;
        cursor->cur_file_id++;
    }
    cursor->cur_pos = read_ctx[1];
    return err;
}
