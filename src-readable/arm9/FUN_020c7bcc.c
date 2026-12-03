// FUN_020c7bcc - readable. matched: src/arm9/FUN_020c7bcc.c
/* Allocate a memory block through the global GameSpy allocator table. */
#include "psz_upper_v1.h"

void *GsMem_Alloc(u32 size)
{
    return g_GsAllocatorTable.allocate(size);
}
