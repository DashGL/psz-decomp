// FUN_02059cd4 - readable. matched: src/arm9/FUN_02059cd4.c
/* Initialize an FSFile handle to the closed, idle state before opening a file or directory. */
#include "psz_nitro_arm_v3.h"

void FS_InitFile(FSFile *file)
{
    FSFileImpl *impl = FS_FILE_IMPL(file);
    impl->link_prev = 0;
    impl->link_next = 0;
    impl->queue_next = 0;
    impl->queue_prev = 0;
    impl->arc = 0;
    impl->command = FS_COMMAND_INVALID;
    impl->stat = 0;
}
