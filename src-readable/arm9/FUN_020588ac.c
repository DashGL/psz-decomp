// FUN_020588ac - readable. matched: src/arm9/FUN_020588ac.c
/* Prepare an FSFile open-by-ID command synchronously and dispatch it to FSi_TranslateCommand. */
#include "psz_nitro_arm_v4.h"

s32 FSi_OpenFileFastCmd(FSFileDetail *file, u32 file_id)
{
    file->stat |= FS_FILE_STAT_SYNC;
    file->arg_buf = file->arc;
    file->arg_len = 0;
    file->arg_dir_pos = 0;
    file->arg_file_id = file_id;
    return FSi_TranslateCommand(file, FS_COMMAND_OPENFILEFAST);
}
