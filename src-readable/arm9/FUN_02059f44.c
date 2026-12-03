// FUN_02059f44 - readable. matched: src/arm9/FUN_02059f44.c
/* Open an FSFile directly from a resolved FSFileID archive/index pair. */
#include "psz_nitro_arm_v3.h"

s32 FS_OpenFileFast(FSFile *file, FSFileID file_id)
{
    FSFileImpl *impl = FS_FILE_IMPL(file);
    if (!file_id.arc)
        return FALSE;
    impl->arc = file_id.arc;
    impl->arg_0 = N3_U32_ADDR(file_id.arc);
    impl->arg_1 = FS_FILE_ID_VOL_ID(file_id);
    if (!FSi_SendCommand(impl, FS_COMMAND_OPENFILEFAST))
        return FALSE;
    impl->stat = (impl->stat | FS_FILE_STATUS_IS_FILE) & ~FS_FILE_STATUS_IS_DIR;
    return TRUE;
}
