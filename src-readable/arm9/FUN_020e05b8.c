// FUN_020e05b8 - readable. matched: src/arm9/FUN_020e05b8.c
/* Allocate an aligned DWC memory block with a 32-byte metadata header. */
#include "psz_upper_v4.h"

void *DwcMem_AllocEx(s32 alloc_type, u32 size, s32 alignment)
{
    void *raw_block = g_DwcMemFuncs.allocate(alloc_type, size + DWC_MEM_HEADER_SIZE, alignment);
    if (raw_block == 0)
        return 0;
    return Upper4_DwcMem_InitBlockHeader(raw_block, size);
}
