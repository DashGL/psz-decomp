// FUN_0205988c - readable. matched: src/arm9/FUN_0205988c.c
/* Unload a NitroFS archive under IRQ lock, canceling pending commands and clearing FAT/FNT table pointers. */
#include "psz_arm_tail_v1.h"

int FS_UnloadArchive(At1FsArchive *arc)
{
    int irq_state = AT1_OS_DisableInterrupts();

    if (At1_FsIsArchiveLoaded(arc)) {
        if (At1_FsIsArchiveTableLoaded(arc)) {}
        {
            int was_async = At1_FsSuspendArchive(arc);
            At1FsFileNode *node, *next_node;
            arc->flags |= FS_ARCHIVE_FLAG_UNLOADING;
            for (node = arc->cmd_list; node; node = next_node) {
                next_node = node->next;
                FSi_NotifyAsyncDone(node, FS_RESULT_CANCELED);
            }
            arc->cmd_list = 0;
            if (was_async)
                FS_ResumeArchive(arc);
            arc->base_offset = 0;
            arc->fat_offset = 0;
            arc->fat_size = 0;
            arc->fnt_offset = 0;
            arc->fnt_size = 0;
            arc->fnt_bak = 0;
            arc->fat_bak = 0;
            arc->flags &= ~FS_ARCHIVE_FLAG_UNLOAD_CLR;
        }
    }
    AT1_OS_RestoreInterrupts(irq_state);
    return 1;
}
