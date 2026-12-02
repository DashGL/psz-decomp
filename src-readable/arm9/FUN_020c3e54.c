// FUN_020c3e54 - readable. matched: src/arm9/FUN_020c3e54.c
/* Bounds-check ZARC entry index, seek to its 48-byte table record, and read it. */
#include <psz_core.h>

int ZARC_FindEntry(ZARCArchive *zarc, ZarcEntry *out_entry, u32 index)
{
    if (index < zarc->entry_count) {
        FS_SeekFile(&zarc->file, zarc->table_offset + zarc->entry_stride * index, FS_SEEK_SET);
        if (FS_ReadFile(&zarc->file, out_entry, sizeof(ZarcEntry)) > 0)
            return 1;
        return 0;
    }
    return 0;
}
