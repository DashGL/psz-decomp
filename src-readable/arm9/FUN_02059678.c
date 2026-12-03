// FUN_02059678 - readable. matched: src/arm9/FUN_02059678.c
/* Zero-initialize a 92-byte FSArchive structure and clear its command and sync queues. */
#include "psz_nitro_arm_v4.h"

void FS_InitArchive(FSArchiveDetail *arc)
{
    MI_CpuFill8(arc, 0, FS_ARCHIVE_STRUCT_SIZE);
    arc->list_tail = 0;
    arc->list_head = 0;
    arc->sync_queue_tail = 0;
    arc->sync_queue_head = 0;
}
