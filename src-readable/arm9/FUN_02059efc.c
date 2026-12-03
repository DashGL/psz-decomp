// FUN_02059efc - readable. matched: src/arm9/FUN_02059efc.c
/* Open a file directly on an archive by raw top/bottom byte offsets and image key. */
#include "psz_nitro_arm_v3.h"

s32 FS_OpenFileDirect(FSFile *file, FSArchive *arc, u32 top_offset, u32 bottom_offset, u32 file_index)
{
    FSFileImpl *impl = FS_FILE_IMPL(file);
    impl->arc = arc;
    impl->arg_2 = file_index;
    impl->arg_0 = top_offset;
    impl->arg_1 = bottom_offset;
    if (!FSi_SendCommand(impl, FS_COMMAND_OPENFILEDIRECT))
        return FALSE;
    impl->stat = (impl->stat | FS_FILE_STATUS_IS_FILE) & ~FS_FILE_STATUS_IS_DIR;
    return TRUE;
}
