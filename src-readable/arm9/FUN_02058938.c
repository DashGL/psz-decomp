// FUN_02058938 - readable. matched: src/arm9/FUN_02058938.c
/* Execute FS_COMMAND_SEEKDIR by reading the 8-byte FNT entry and populating the directory cursor. */
#include "psz_nitro_arm_v5.h"

s32 FSi_SeekDirCommand(FSFileRec *file)
{
    FSFntDirEntry fnt_entry;
    FSArchiveReadPos read_pos;
    FSArchive *arc = file->arc;
    FSDirPos *dir_pos = &file->arg.seek_dir.pos;
    s32 read_res;
    read_pos.arc = arc;
    read_pos.pos = arc->fnt + (dir_pos->own_id << 3);
    read_res = FSi_ReadFromArchive(&read_pos, &fnt_entry, sizeof(fnt_entry));
    if (read_res == FS_RESULT_SUCCESS) {
        file->prop.dir.pos = *dir_pos;
        if (dir_pos->index == 0 && dir_pos->pos == 0) {
            file->prop.dir.pos.index = fnt_entry.first_file_id;
            file->prop.dir.pos.pos = arc->fnt + fnt_entry.subtable_offset;
        }
        file->prop.dir.parent = fnt_entry.parent_or_count & FS_DIR_ID_MASK;
    }
    return read_res;
}
