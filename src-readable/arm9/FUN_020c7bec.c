// FUN_020c7bec - readable. matched: src/arm9/FUN_020c7bec.c
/* Free a non-NULL memory block through the global GameSpy allocator table. */
#include "psz_upper_v2.h"

void GsMem_Free(void *block)
{
    if (block)
        g_GsGlobalAlloc.release(block);
}
