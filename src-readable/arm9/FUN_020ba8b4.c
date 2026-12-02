// FUN_020ba8b4 - readable. matched: src/arm9/FUN_020ba8b4.c
/* Release a heap buffer allocation through the primary heap deallocator. */
#include <psz_engine.h>

void psz_delete_buf(void *ptr)
{
    psz_free(ptr);
}
