// FUN_02060d2c - readable. matched: src/arm9/FUN_02060d2c.c
/* Background task that opens an archive slice via FS, reads the segment data, and marks it ready. */
#include "psz_nitro_arm_v5.h"

void MBi_TaskLoadFile(MBFileLoadTask *task)
{
    FSFile seg_file;
    MBFileLoadOwner *load_owner = task->owner;
    MBFileLoadRec *load_rec = task->rec;
    FSArchive *target_arc = FS_FindArchive(load_owner->arc_name, load_owner->arc_name_len);
    if (!target_arc)
        target_arc = load_owner->default_arc;
    FS_InitFile(&seg_file);
    if (FS_OpenFileDirect(&seg_file, target_arc, load_rec->offset, load_rec->offset + load_rec->size, ~0u)) {
        if (FS_ReadFile(&seg_file, load_rec->dst, load_rec->size) == load_rec->size)
            load_rec->state = MB_CACHE_STATE_READY;
        FS_CloseFile(&seg_file);
    }
    if (load_rec->state != MB_CACHE_STATE_READY) {
        load_rec->offset = 0;
        load_rec->state = MB_CACHE_STATE_READY;
    }
}
