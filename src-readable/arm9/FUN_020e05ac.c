// FUN_020e05ac - readable. matched: src/arm9/FUN_020e05ac.c
/* Allocate a 32-byte-aligned DWC memory block for the given allocation type. */
#include "psz_upper_v1.h"

void *DwcMem_Alloc(s32 mem_type, u32 size)
{
    return DwcMem_AllocAligned(mem_type, size, DWC_MEM_DEFAULT_ALIGN);
}
