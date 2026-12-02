// FUN_020127c0 - readable. matched: src/arm9/FUN_020127c0.c
/* Return a direct pointer to an indexed file entry inside a mounted NARC archive image. */
#include <psz_sdk_arm.h>

void *NNS_FndGetArchiveFileByIndex(void *archive_ptr, u32 file_idx)
{
    NnsFndArchive *arc = archive_ptr;
    NnsFndArchiveFat *fat_tbl = arc->fat_data;
    void *file_addr = 0;

    if (file_idx < fat_tbl->num_files)
        file_addr = arc->file_image + fat_tbl->entries[file_idx].file_top;
    return file_addr;
}
