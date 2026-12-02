// FUN_020ba8a0 - readable. matched: src/arm9/FUN_020ba8a0.c
/* Allocate a 16-byte-aligned block from the game heap (C++ operator new[]). */
#include <psz_engine.h>

void *psz_new_array(u32 byte_size)
{
    return psz_alloc_aligned(byte_size, HEAP_DEFAULT_ALIGN);
}
