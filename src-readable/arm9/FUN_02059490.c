// FUN_02059490 - readable. matched: src/arm9/FUN_02059490.c
/* Execute a synchronous FSFile command, release it, kick the next queued command, and return ok. */
#include "psz_nitro_arm_v4.h"

s32 FSi_ExecuteSyncCommand(FSFileDetail *file)
{
    FSFileDetail *next_cmd;
    s32 cmd_res = FSi_TranslateCommand(file, file->command);
    FSi_ReleaseCommand(file, cmd_res);
    next_cmd = FSi_NextCommand(file->arc);
    if (next_cmd)
        FSi_ExecuteAsyncCommand(next_cmd);
    return file->error == 0;
}
