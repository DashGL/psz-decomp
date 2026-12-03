// FUN_020591e8 - readable. matched: src/arm9/FUN_020591e8.c
/* Advance a NitroFS archive command queue: flush canceled entries, wake/return next command, or mark idle/suspended. */
#include "psz_arm_tail_v1.h"

At1FsFileQueueNode *FSi_NextCommand(At1FsArchiveQueue *archive)
{
    u32 irq_state = AT1_OS_DisableInterrupts();

    if (At1_FsArcIsCanceling(archive)) {
        At1FsFileQueueNode *req;
        archive->flag &= ~0x20u;
        req = AT1_FS_VOL_LIST_HEAD(archive);
        while (req) {
            At1FsFileQueueNode *next_req = req->link.next;
            if (At1_FsFileIsCanceling(req)) {
                if (AT1_FS_VOL_LIST_HEAD(archive) == req)
                    AT1_FS_VOL_LIST_HEAD(archive) = next_req;
                FSi_NotifyAsyncDone(AT1_PTR(req), FS_RESULT_CANCELED);
                if (!next_req)
                    next_req = AT1_FS_VOL_LIST_HEAD(archive);
            }
            req = next_req;
        }
    }
    {
        At1FsFileQueueNode *req;
        if (!At1_FsArcIsSuspending(archive) && !At1_FsArcIsSuspended(archive) && (req = AT1_FS_VOL_LIST_HEAD(archive))) {
            int activate = !At1_FsArcIsBusy(archive);
            if (activate)
                archive->flag |= 0x10;
            AT1_OS_RestoreInterrupts(irq_state);
            if (activate && (archive->proc_flag & 0x200))
                archive->proc(req, 9);
            irq_state = AT1_OS_DisableInterrupts();
            req->stat |= 0x40;
            if (At1_FsFileIsSync(req)) {
                OS_WakeupThreadDirect(req->queue);
                AT1_OS_RestoreInterrupts(irq_state);
                return 0;
            }
            AT1_OS_RestoreInterrupts(irq_state);
            return req;
        }
    }
    if (At1_FsArcIsBusy(archive)) {
        archive->flag &= ~0x10u;
        if (archive->proc_flag & 0x400) {
            At1FsFileQueueNode temp_file;
            AT1_FS_InitFile(&temp_file);
            temp_file.arc = archive;
            archive->proc(&temp_file, 10);
        }
    }
    if (At1_FsArcIsSuspending(archive)) {
        archive->flag = (archive->flag & ~0x40u) | 0x08u;
        OS_WakeupThreadDirect(archive->suspend_queue);
    }
    AT1_OS_RestoreInterrupts(irq_state);
    return 0;
}
