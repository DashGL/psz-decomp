// FUN_0205860c - readable. matched: src/arm9/FUN_0205860c.c
/* Execute a NitroFS archive command via user hook or default handler, sleeping if sync and finishing async. */
#include "psz_arm_tail_v1.h"

int FSi_TranslateCommand(At1FsFileNode *file, int cmd)
{
    int result;
    At1FsArchive *arc = file->archive;
    u32 cmd_bit = 1u << cmd;

    if (AT1_BOOL_NEZ(file->status & FS_FILE_STATUS_SYNC))
        arc->flags |= FS_ARCHIVE_FLAG_ASYNC_BUSY;
    else
        arc->flags |= FS_ARCHIVE_FLAG_SYNC_BUSY;
    if (arc->proc_flag & cmd_bit) {
        result = arc->user_proc(file, cmd);
        switch (result) {
        case 0:
        case 1:
        case 4:
            file->error = result;
            break;
        case FS_RESULT_PROC_UNKNOWN:
            arc->proc_flag &= ~cmd_bit;
            result = FS_RESULT_PROC_DEFAULT;
            break;
        }
    } else
        result = FS_RESULT_PROC_DEFAULT;
    if (result == FS_RESULT_PROC_DEFAULT)
        result = g_FsDefaultCmdTable[cmd](file);
    if (result == FS_RESULT_PROC_ASYNC) {
        if (AT1_BOOL_NEZ(file->status & FS_FILE_STATUS_SYNC)) {
            int irq_state = AT1_OS_DisableInterrupts();
            if (AT1_BOOL_NEZ(arc->flags & FS_ARCHIVE_FLAG_ASYNC_BUSY))
                do
                    OS_SleepThread(AT1_PTR(&arc->sync_wait_queue));
                while (AT1_BOOL_NEZ(arc->flags & FS_ARCHIVE_FLAG_ASYNC_BUSY));
            result = file->error;
            AT1_OS_RestoreInterrupts(irq_state);
        }
    } else if (!AT1_BOOL_NEZ(file->status & FS_FILE_STATUS_SYNC)) {
        arc->flags &= ~FS_ARCHIVE_FLAG_SYNC_BUSY;
        FSi_NotifyAsyncDone(file, result);
    } else {
        arc->flags &= ~FS_ARCHIVE_FLAG_ASYNC_BUSY;
        file->error = result;
    }
    return result;
}
