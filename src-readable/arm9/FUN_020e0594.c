// FUN_020e0594 - readable. matched: src/arm9/FUN_020e0594.c
/* Return the payload byte size recorded in a DWC memory block header. */
#include "psz_upper_v4.h"

u32 DwcMem_GetBlockSize(void *block_ptr)
{
    return Upper4_DwcMem_GetBlockHeader(block_ptr)->size;
}
