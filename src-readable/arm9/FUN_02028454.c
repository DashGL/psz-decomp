// FUN_02028454 - readable. matched: src/arm9/FUN_02028454.c
/* Allocate a 4-byte-header-prefixed buffer via the SOC allocator callback. */
#include <psz_nns_arm_v2.h>

void *SOCi_Alloc(u32 size)
{
    u32 alloc_bytes = size + 4;
    u32 *block = g_SocMemAllocTable.alloc_fn(0, alloc_bytes);

    if (block) {
        *block = alloc_bytes;
        block++;
    }
    return block;
}
