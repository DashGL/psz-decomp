// FUN_020587ec - readable. matched: src/arm9/FUN_020587ec.c
/* Perform a synchronous table/data read from an FSArchive, sleeping if the driver runs async. */
#include "psz_nitro_arm_v5.h"

s32 FSi_ReadFromArchive(FSArchiveReadPos *read_pos, void *buf, u32 len)
{
    FSArchive *arc = read_pos->arc;
    s32 read_res;
    arc->flag |= FS_ARCHIVE_FLAG_IS_SYNC;
    read_res = arc->table_func(arc, buf, read_pos->pos, len);
    switch (read_res) {
    case FS_RESULT_SUCCESS:
    case FS_RESULT_FAILURE:
        arc->flag &= ~FS_ARCHIVE_FLAG_IS_SYNC;
        break;
    case FS_RESULT_PROC_ASYNC: {
        OSIntrMode prev_irq = OS_DisableInterrupts();
        if (N5_BOOL(arc->flag & FS_ARCHIVE_FLAG_IS_SYNC))
            do { OS_SleepThread(arc->sync_queue); } while (N5_BOOL(arc->flag & FS_ARCHIVE_FLAG_IS_SYNC));
        OS_RestoreInterrupts(prev_irq);
        read_res = arc->current_file->error;
        break;
    }
    }
    read_pos->pos += len;
    return read_res;
}
