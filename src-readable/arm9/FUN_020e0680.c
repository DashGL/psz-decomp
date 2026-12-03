// FUN_020e0680 - readable. matched: src/arm9/FUN_020e0680.c
/* Allocate an explicitly aligned DWC memory block using default allocation type 5. */
#include "psz_upper_v1.h"

void *DwcMem_AllocAlignedDefault(s32 alignment, u32 size)
{
    return DwcMem_AllocAligned(DWC_MEM_TYPE_DEFAULT, size, alignment);
}
