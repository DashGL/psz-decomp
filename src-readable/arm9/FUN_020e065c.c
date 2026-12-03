// FUN_020e065c - readable. matched: src/arm9/FUN_020e065c.c
/* Reallocate a DWC memory block using default allocation type 5. */
#include "psz_upper_v4.h"

void *DwcMem_ReallocDefault(const void *block_ptr, s32 size)
{
    return DwcMem_Realloc(DWC_MEM_TYPE_DEFAULT, block_ptr, size, size);
}
