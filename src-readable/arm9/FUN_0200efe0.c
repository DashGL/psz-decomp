// FUN_0200efe0 - readable. matched: src/arm9/FUN_0200efe0.c
/* Return the cached memory address of file_id in the current sound archive's FAT, or NULL if out of range. */
#include <psz_sdk_arm_v3.h>

void *NNS_SndArcGetFileAddress(u32 file_id)
{
    NnsV3SndArc *arc = g_NnsSndArcCurrent;
    NnsV3SndArcFatBlock *fat = arc->fat;

    if (file_id >= fat->count)
        return 0;
    return fat->entries[file_id].mem_addr;
}
