// FUN_020e0650 - readable. matched: src/arm9/FUN_020e0650.c
/* Allocate a 32-byte-aligned DWC memory block using default allocation type 5. */
#include "psz_upper_v1.h"

void *DwcMem_AllocDefault(u32 size)
{
    return DwcMem_Alloc(DWC_MEM_TYPE_DEFAULT, size);
}
