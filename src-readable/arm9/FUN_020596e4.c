// FUN_020596e4 - readable. matched: src/arm9/FUN_020596e4.c
/* Register a unique 1-to-3-character archive name in the global FS archive list. */
#include "psz_nitro_arm_v5.h"

s32 FS_RegisterArchiveName(FSArchive *arc, const char *name, u32 name_len)
{
    s32 registered = 0;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (!FS_FindArchive(name, name_len)) {
        FSArchive *cursor = g_FsArchiveList.head;
        if (!cursor) {
            g_FsArchiveList.head = arc;
            g_FsArchiveList.current_dir_arc = arc;
            g_FsArchiveList.current_dir_pos = 0;
            g_FsArchiveList.current_dir_index = 0;
            g_FsArchiveList.current_dir_id = 0;
        } else {
            while (cursor->next)
                cursor = cursor->next;
            cursor->next = arc;
            arc->prev = cursor;
        }
        arc->name_packed = FSi_PackArchiveName(name, name_len);
        arc->flag |= FS_ARCHIVE_FLAG_REGISTER;
        registered = 1;
    }
    OS_RestoreInterrupts(prev_irq);
    return registered;
}
