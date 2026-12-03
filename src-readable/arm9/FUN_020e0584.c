// FUN_020e0584 - readable. matched: src/arm9/FUN_020e0584.c
/* Stamp the 'DWCM' magic and size into a DWC memory header and return the user payload pointer. */
#include "psz_upper_v1.h"

void *DwcMem_InitBlockHeader(DwcMemBlockHeader *hdr, u32 size)
{
    hdr->magic = DWC_MEM_BLOCK_MAGIC;
    hdr->size = size;
    return hdr + 1;
}
