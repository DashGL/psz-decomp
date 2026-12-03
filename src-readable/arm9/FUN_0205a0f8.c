// FUN_0205a0f8 - readable. matched: src/arm9/FUN_0205a0f8.c
/* Request cancellation of an active asynchronous FSFile command under interrupt lock. */
#include "psz_nitro_arm_v3.h"

void FS_CancelFile(FSFile *file)
{
    FSFileImpl *impl = FS_FILE_IMPL(file);
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 is_busy;

    is_busy = N3_BOOL(impl->stat & FS_FILE_STATUS_BUSY);
    if (is_busy) {
        impl->stat = impl->stat | FS_FILE_STATUS_CANCEL;
        impl->arc->flag = impl->arc->flag | FS_ARCHIVE_FLAG_CANCELING;
    }
    OS_RestoreInterrupts(prev_irq);
}
