// FUN_02059ebc - readable. matched: src/arm9/FUN_02059ebc.c
/* Resolve a file path string into an FSFileID using a temporary stack-allocated FSFile. */
#include "psz_nitro_arm_v4.h"

s32 FS_ConvertPathToFileID(void *file_id_out, void *path)
{
    FSFile temp_file;
    FS_InitFile(&temp_file);
    return FSi_FindPath(&temp_file, path, file_id_out, 0) != 0;
}
