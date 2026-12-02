// FUN_020c3538 - readable. matched: src/arm9/FUN_020c3538.c
/* Finalize an async overlay load once its FSFile read is no longer busy. */
#include <psz_core.h>

void OverlaySlot_FinishLoad(OverlaySlot *slot)
{
    u32 busy = 1;

    if ((slot->file.stat & FS_FILE_STATUS_BUSY) == 0)
        busy = 0;
    if (busy == 0) {
        FS_CloseFile(&slot->file);
        FS_StartOverlay(&slot->info);
        slot->loading = 0;
        slot->loaded = 1;
    }
}
