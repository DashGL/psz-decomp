// FUN_020593fc - readable. matched: src/arm9/FUN_020593fc.c
/* Drain queued asynchronous FS commands on an archive until empty, synchronous-owned, or deferred. */
#include "psz_nitro_arm_v5.h"

void FSi_ExecuteAsyncCommand(FSFileRec *file)
{
    FSArchive *arc = file->arc;
    while (file) {
        OSIntrMode prev_irq = OS_DisableInterrupts();
        file->stat |= FS_FILE_STATUS_OPERATING;
        if (N5_BOOL(file->stat & FS_FILE_STATUS_SYNC)) {
            OS_WakeupThread(N5_PTR(file->wait_queue));
            OS_RestoreInterrupts(prev_irq);
            return;
        }
        file->stat |= FS_FILE_STATUS_ASYNC;
        OS_RestoreInterrupts(prev_irq);
        if (FSi_ExecuteCommand(file, file->command) == FS_RESULT_PROC_ASYNC)
            return;
        file = FSi_NextCommand(arc);
    }
}
