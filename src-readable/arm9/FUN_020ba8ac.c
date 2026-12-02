// FUN_020ba8ac - readable. matched: src/arm9/FUN_020ba8ac.c
// Release a heap allocation back to the game allocator (C++ operator delete).
#include <psz_core.h>

void psz_delete(void *ptr)
{
    psz_free(ptr);
}
