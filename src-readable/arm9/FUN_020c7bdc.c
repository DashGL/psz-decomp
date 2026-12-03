// FUN_020c7bdc - readable. matched: src/arm9/FUN_020c7bdc.c
/* Resize an allocated memory block through the global GameSpy allocator table. */
#include "psz_upper_v1.h"

void *GsMem_Realloc(void *block, u32 new_size)
{
    return g_GsAllocatorTable.resize(block, new_size);
}
