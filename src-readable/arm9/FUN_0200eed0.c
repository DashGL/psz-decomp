// FUN_0200eed0 - readable. matched: src/arm9/FUN_0200eed0.c
/* Return the byte size of a sound archive file entry from the active FAT table. */
#include <psz_sdk_arm.h>

u32 NNS_SndArcGetFileSize(u32 file_id)
{
    NnsSndArcFat *fat_tbl = g_NnsSndArcCurrent->fat;

    if (file_id >= fat_tbl->count)
        return 0;
    return fat_tbl->entries[file_id].size;
}
