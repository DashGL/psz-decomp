// FUN_020d1f58 - readable. matched: src/arm9/FUN_020d1f58.c
/* Return the payload buffer pointer for a GPI transfer record, indirecting pointer-backed entries. */
#include "psz_upper_v3.h"

void *Gpi_GetTransferDataPtr(GpiTransferData *entry)
{
    if (!entry)
        return 0;
    if (entry->storage_type == GPI_TRANSFER_TYPE_PTR)
        return entry->data_ptr;
    return &entry->data_ptr;
}
