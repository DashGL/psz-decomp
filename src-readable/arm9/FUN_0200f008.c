// FUN_0200f008 - readable. matched: src/arm9/FUN_0200f008.c
/* Store the loaded memory address of a sound archive file entry into the active FAT table. */
#include <psz_sdk_arm.h>

void NNS_SndArcSetFileAddress(u32 file_id, void *mem_addr)
{
    NnsSndArcFat *fat_tbl = g_NnsSndArcCurrent->fat;

    fat_tbl->entries[file_id].mem = mem_addr;
}
