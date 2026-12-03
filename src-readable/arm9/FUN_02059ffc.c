// FUN_02059ffc - readable. matched: src/arm9/FUN_02059ffc.c
/* Close an open FSFile by dispatching FS_COMMAND_CLOSEFILE and clearing its archive binding. */
#include "psz_nitro_arm_v4.h"

int FS_CloseFile(FSFile *file)
{
    FSFileDetail *detail = FS_FILE_DETAIL(file);
    if (!FSi_SendCommand(file, FS_COMMAND_CLOSEFILE))
        return 0;
    detail->arc = 0;
    detail->command = FS_RESULT_ERROR_CLOSED;
    detail->stat &= ~FS_FILE_STAT_OPEN_MASK;
    return 1;
}
