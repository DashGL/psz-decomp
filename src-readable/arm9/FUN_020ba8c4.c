// FUN_020ba8c4 - readable. matched: src/arm9/FUN_020ba8c4.c
// Release an array heap allocation back to the game allocator (C++ operator delete[]).
#include <psz_core.h>

void psz_delete_array(void *ptr)
{
    psz_free(ptr);
}
