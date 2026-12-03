// FUN_02059fb4 - readable. matched: src/arm9/FUN_02059fb4.c
/* Open an FSFile by resolving its archive path into an FSFileID and calling FS_OpenFileFast. */
#include "psz_nitro_arm_v3.h"

int FS_OpenFile(FSFile *file, const char *path)
{
    FSFileID resolved_id;
    if (FS_ConvertPathToFileID(&resolved_id, path)) {
        if (FS_OpenFileFast(file, resolved_id))
            return TRUE;
    }
    return FALSE;
}
