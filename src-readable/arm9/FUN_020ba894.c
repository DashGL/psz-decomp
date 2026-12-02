// FUN_020ba894 - readable. matched: src/arm9/FUN_020ba894.c
// Allocate a 16-byte-aligned block from the game heap (C++ operator new).
// name-prov: size - matches allocation byte-count role in twin and callers.
#include <psz_core.h>

void *psz_new(unsigned int size)
{
    return psz_alloc_aligned(size, 16);
}
