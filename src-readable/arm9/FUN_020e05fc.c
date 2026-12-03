// FUN_020e05fc - readable. matched: src/arm9/FUN_020e05fc.c
/* Reallocate a DWC memory block with default 32-byte alignment. */
#include "psz_upper_v4.h"

void *DwcMem_Realloc(s32 alloc_type, const void *block_ptr, s32 old_size, s32 new_size)
{
    return Upper4_DwcMem_ReallocAligned(alloc_type, block_ptr, old_size, new_size, DWC_MEM_DEFAULT_ALIGN);
}
