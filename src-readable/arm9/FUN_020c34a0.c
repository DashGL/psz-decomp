// FUN_020c34a0 - readable. matched: src/arm9/FUN_020c34a0.c
/* Cancel and close any in-flight async overlay FSFile read, marking the overlay slot released. */
#include "psz_upper_v7.h"

OverlaySlot *UpperOverlaySlot_Dtor(OverlaySlot *slot)
{
    if (slot->loading) {
        FsFile_CancelAsync(&slot->file);
        FS_CloseFile(&slot->file);
        slot->loading = 0;
        slot->loaded = 1;
    }
    return slot;
}
