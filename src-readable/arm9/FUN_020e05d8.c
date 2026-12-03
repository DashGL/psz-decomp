// FUN_020e05d8 - readable. matched: src/arm9/FUN_020e05d8.c
/* Free a DWC memory block by passing its 32-byte header to the release hook. */
#include "psz_upper_v4.h"

void DwcMem_Free(s32 alloc_type, void *block_ptr, s32 unused_size)
{
    if (block_ptr) {
        DwcMemBlockHeader *header = Upper4_DwcMem_GetBlockHeader(block_ptr);
        g_DwcMemFuncs.release(alloc_type, header, header->size + DWC_MEM_HEADER_SIZE);
    }
}
