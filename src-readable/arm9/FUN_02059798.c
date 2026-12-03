// FUN_02059798 - readable. matched: src/arm9/FUN_02059798.c
/* Unlink an archive from the global FS archive list and reset current directory if it pointed here. */
#include "psz_nitro_arm_v5.h"

void FS_ReleaseArchiveName(FSArchive *arc)
{
    OSIntrMode prev_irq;
    if (!arc->name_packed)
        return;
    prev_irq = OS_DisableInterrupts();
    if (arc->next)
        arc->next->prev = arc->prev;
    if (arc->prev)
        arc->prev->next = arc->next;
    arc->name_packed = 0;
    arc->prev = 0;
    arc->next = 0;
    arc->flag &= ~FS_ARCHIVE_FLAG_REGISTER;
    if (g_FsArchiveList.current_dir_arc == arc) {
        g_FsArchiveList.current_dir_arc = g_FsArchiveList.head;
        g_FsArchiveList.current_dir_pos = 0;
        g_FsArchiveList.current_dir_index = 0;
        g_FsArchiveList.current_dir_id = 0;
    }
    OS_RestoreInterrupts(prev_irq);
}
