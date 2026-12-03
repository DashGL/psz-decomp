// FUN_020594d4 - readable. matched: src/arm9/FUN_020594d4.c
/* Enqueue a NitroFS command onto its archive list, starting immediately if idle or waiting if synchronous. */
#include "psz_arm_tail_v1.h"

int FSi_SendCommand(void *request_raw, u32 command)
{
    At1FsFileQueueNode *request = AT1_PTR(request_raw);
    At1FsArchiveQueue *archive = request->arc;
    u32 irq_state, cmd_mask = 1u << command;

    request->command = command;
    request->error = 2;
    request->stat |= 1;
    irq_state = AT1_OS_DisableInterrupts();
    if (archive->flag & 128) {
        FSi_NotifyAsyncDone(AT1_PTR(request), FS_RESULT_CANCELED);
        AT1_OS_RestoreInterrupts(irq_state);
        return 0;
    }
    if (cmd_mask & 0x1fc)
        request->stat |= 4;
    At1_FsAppendToList(request, &archive->list);
    if (!At1_FsArcIsSuspended(archive) && !At1_FsArcIsBusy(archive)) {
        archive->flag |= 16;
        AT1_OS_RestoreInterrupts(irq_state);
        if (archive->proc_flag & 512)
            archive->proc(request, 9);
        {
            u32 locked_irq = AT1_OS_DisableInterrupts();
            request->stat |= 64;
            if (!At1_FsFileIsSync(request)) {
                AT1_OS_RestoreInterrupts(locked_irq);
                FSi_ExecuteAsyncCommand(request);
                return 1;
            }
            AT1_OS_RestoreInterrupts(locked_irq);
        }
    } else {
        if (!At1_FsFileIsSync(request)) {
            AT1_OS_RestoreInterrupts(irq_state);
            return 1;
        }
        AT1_FS_WAIT_SYNC_READY(request);
        AT1_OS_RestoreInterrupts(irq_state);
    }
    return FSi_ExecuteSyncCommand(request);
}
