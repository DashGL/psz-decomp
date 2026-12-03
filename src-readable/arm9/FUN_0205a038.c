// FUN_0205a038 - readable. matched: src/arm9/FUN_0205a038.c
/* Block until an FSFile's asynchronous command finishes, taking over synchronous execution if idle. */
#include "psz_nitro_arm_v5.h"

static inline s32 FSi_IsFileBusy(const FSFileRec *file)
{
    return N5_BOOL(file->stat & FS_FILE_STATUS_BUSY);
}

s32 FS_WaitAsync(FSFileRec *file)
{
    s32 became_owner = 0;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (FSi_IsFileBusy(file)) {
        became_owner = ((file->stat & (FS_FILE_STATUS_OPERATING | FS_FILE_STATUS_SYNC)) == 0);
        if (became_owner) {
            file->stat |= FS_FILE_STATUS_SYNC;
            do { OS_SleepThread(file->wait_queue); } while ((file->stat & FS_FILE_STATUS_OPERATING) == 0);
        } else {
            do { OS_SleepThread(file->wait_queue); } while (FSi_IsFileBusy(file));
        }
    }
    OS_RestoreInterrupts(prev_irq);
    if (became_owner)
        return FSi_ExecuteSyncCommand(file);
    return file->error == FS_RESULT_SUCCESS;
}
