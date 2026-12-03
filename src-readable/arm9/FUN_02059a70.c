// FUN_02059a70 - readable. matched: src/arm9/FUN_02059a70.c
/* Unload cached FAT/FNT memory tables from an FSArchive and return the freed buffer pointer. */
#include "psz_nitro_arm_v5.h"

void *FS_UnloadArchiveTables(FSArchive *arc)
{
    void *freed_mem = 0;
    u32 is_loaded = arc->flag;
    if (is_loaded & FS_ARCHIVE_FLAG_LOADED)
        is_loaded = 1;
    else
        is_loaded = N5_U32(freed_mem);
    if (is_loaded) {
        s32 was_suspended = FS_SuspendArchive(arc);
        u32 has_table = arc->flag;
        if (has_table & FS_ARCHIVE_FLAG_TABLE_LOAD)
            has_table = 1;
        else
            has_table = 0;
        if (has_table) {
            arc->flag &= ~FS_ARCHIVE_FLAG_TABLE_LOAD;
            freed_mem = arc->load_mem;
            arc->load_mem = 0;
            arc->fat = arc->fat_bak;
            arc->fnt = arc->fnt_bak;
            arc->table_func = arc->read_func;
        }
        if (was_suspended)
            FS_ResumeArchive(arc);
    }
    return freed_mem;
}
