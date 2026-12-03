// FUN_0205a1cc - readable. matched: src/arm9/FUN_0205a1cc.c
/* Resolve a directory path and update the current working directory position on success. */
#include "psz_nitro_arm_v3.h"

s32 FS_ChangeDir(const char *path)
{
    FSDirPos dir_pos;
    FSFile tmp_file;

    FS_InitFile(&tmp_file);
    if (!FSi_FindPath(&tmp_file, path, 0, &dir_pos))
        return FALSE;
    g_FsCurrentDirPos = dir_pos;
    return TRUE;
}
