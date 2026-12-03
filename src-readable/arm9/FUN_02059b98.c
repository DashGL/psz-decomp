// FUN_02059b98 - readable. matched: src/arm9/FUN_02059b98.c
/* Resume a suspended FSArchive and kick off the next queued asynchronous command if any. */
#include "psz_nitro_arm_v3.h"

u32 FS_ResumeArchive(FSArchive *arc)
{
    void *next_cmd = 0;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 was_suspended = (arc->flag & FS_ARCHIVE_FLAG_SUSPENDING) != 0;
    u32 was_active = (was_suspended == 0);
    if (!was_active) {
        arc->flag &= ~FS_ARCHIVE_FLAG_SUSPENDING;
        next_cmd = FSi_NextCommand(arc);
    }
    OS_RestoreInterrupts(prev_irq);
    if (next_cmd)
        FSi_ExecuteAsyncCommand(next_cmd);
    return was_active;
}
