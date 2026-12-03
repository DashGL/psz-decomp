// FUN_02059afc - readable. matched: src/arm9/FUN_02059afc.c
/* Suspend a mounted FSArchive, sleeping until any in-flight command completes. */
#include "psz_nitro_arm_v3.h"

s32 FS_SuspendArchive(FSArchive *arc)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    s32 did_suspend = !N3_ENUM_BOOL(arc->flag & FS_ARCHIVE_FLAG_SUSPENDING);
    if (did_suspend) {
        if (N3_ENUM_BOOL(FS_ARCHIVE_FLAG_VOL(arc) & FS_ARCHIVE_FLAG_RUNNING)) {
            arc->flag |= FS_ARCHIVE_FLAG_SUSPEND_WAIT;
            do
                OS_SleepThread(arc->sync_q);
            while (N3_ENUM_BOOL(arc->flag & FS_ARCHIVE_FLAG_SUSPEND_WAIT));
        } else
            arc->flag |= FS_ARCHIVE_FLAG_SUSPENDING;
    }
    OS_RestoreInterrupts(prev_irq);
    return did_suspend;
}
