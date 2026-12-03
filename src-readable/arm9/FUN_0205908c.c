// FUN_0205908c - readable. matched: src/arm9/FUN_0205908c.c
/* Execute FS_COMMAND_OPENFILEFAST by reading the 8-byte FAT entry and opening the direct range. */
#include "psz_nitro_arm_v5.h"

s32 FSi_OpenFileFastCommand(FSFileRec *file)
{
    FSFatEntry fat_entry;
    FSArchiveReadPos read_pos;
    FSArchive *owner_arc = file->arc;
    u32 file_id = file->arg.open_direct.bottom;
    u32 fat_off = file_id * 8;
    if (fat_off >= owner_arc->fat_size)
        return FS_RESULT_FAILURE;
    read_pos.arc = owner_arc;
    read_pos.pos = owner_arc->fat + fat_off;
    {
        s32 read_res = FSi_ReadFromArchive(&read_pos, &fat_entry, sizeof(fat_entry));
        if (read_res)
            return read_res;
    }
    file->arg.open_direct.top = fat_entry.top;
    file->arg.open_direct.bottom = fat_entry.bottom;
    file->arg.open_direct.index = file_id;
    return FSi_ExecuteCommand(file, FS_COMMAND_OPENFILEDIRECT);
}
