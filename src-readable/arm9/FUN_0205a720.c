// FUN_0205a720 - readable. matched: src/arm9/FUN_0205a720.c
/* Open an overlay's backing file, clear its BSS segment, and start an asynchronous image read. */
#include "psz_nitro_arm_v5.h"

int FS_LoadOverlayImageAsync(FSOverlayInfo *ov, FSFile *file)
{
    FS_InitFile(file);
    if (!FS_OpenFileFast(file, FS_GetOverlayFileID(ov)))
        return 0;
    s32 img_size = FSi_GetOverlayBinarySize(ov);
    FSi_ClearOverlayBss(ov);
    if (img_size == FS_ReadFileAsync(file, N5_PTR(N5_OV_INFO(ov)->ram_address), img_size))
        return 1;
    FS_CloseFile(file);
    return 0;
}
