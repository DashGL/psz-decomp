// FUN_020ba8bc - readable. matched: src/arm9/FUN_020ba8bc.c
/* Allocate a block with explicit byte alignment from the game heap. */
#include <psz_engine.h>

void *psz_alloc_array_aligned(u32 byte_size, s32 alignment)
{
    return psz_alloc_aligned(byte_size, alignment);
}
