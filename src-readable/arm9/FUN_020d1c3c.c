// FUN_020d1c3c - readable. matched: src/arm9/FUN_020d1c3c.c
/* Locate a GPI transfer by index, reset its offset, and resume it. */
#include "psz_upper_v3.h"

s32 Gpi_ResetAndStartTransfer(void *conn, s32 transfer_index, void *transfer_arg)
{
    GpiTransferEntry *entry = Gpi_FindTransferByIndex(conn, transfer_index);
    if (!entry)
        return 0;
    entry->offset = 0;
    return Gpi_ResumeTransfer(entry, transfer_arg);
}
