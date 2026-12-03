// FUN_0200e834 - readable. matched: src/arm9/FUN_0200e834.c
/* Open a NitroSystem sound archive (.sdat) via FS, initialize its header/tables, and make it current. */
#include <psz_sdk_arm_v3.h>

u32 NNS_SndArcInit(NnsV3SndArc *arc, const char *path, void *heap, u32 load_flag)
{
    u32 ok;

    arc->info = 0;
    arc->fat = 0;
    arc->symbol = 0;
    arc->load_block_size = 0;
    if (!FS_ConvertPathToFileID(&arc->file_id, path))
        return 0;
    FS_InitFile(&arc->file);
    if (!FS_OpenFileFast(&arc->file, arc->file_id))
        return 0;
    arc->file_open = 1;
    ok = NNSi_SndArcInitOnMemory(arc, heap, load_flag);
    if (!ok)
        return 0;
    g_NnsSndArcCurrent = arc;
    return 1;
}
