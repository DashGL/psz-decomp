// FUN_02059c28 - readable. matched: src/arm9/FUN_02059c28.c
/* Complete a pending asynchronous or synchronous archive I/O operation and dispatch the next item. */
#include "psz_nitro_arm_v5.h"

void FS_NotifyArchiveAsyncEnd(FSArchive *arc, s32 result)
{
    u32 is_async = arc->flag;
    if (is_async & FS_ARCHIVE_FLAG_IS_ASYNC)
        is_async = 1;
    else
        is_async = 0;
    if (is_async) {
        FSFileRec *done_file = arc->current_file;
        arc->flag &= ~FS_ARCHIVE_FLAG_IS_ASYNC;
        FSi_NotifyCommandDone(done_file, result);
        FSFileRec *next_file = FSi_NextCommand(arc);
        if (next_file)
            FSi_ExecuteAsyncCommand(next_file);
    } else {
        FSFileRec *sync_file = arc->current_file;
        OSIntrMode prev_irq = OS_DisableInterrupts();
        sync_file->error = result;
        arc->flag &= ~FS_ARCHIVE_FLAG_IS_SYNC;
        OS_WakeupThread(N5_PTR(arc->sync_queue));
        OS_RestoreInterrupts(prev_irq);
    }
}
