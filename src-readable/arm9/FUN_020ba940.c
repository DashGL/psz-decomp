// FUN_020ba940 - readable. matched: src/arm9/FUN_020ba940.c
/* Release an allocation back to the secondary heap allocator. */
#include <psz_engine.h>

void HeapMgr_ReleaseSecondary(void *ptr)
{
    HeapMgr_FreeSecondary(ptr);
}
