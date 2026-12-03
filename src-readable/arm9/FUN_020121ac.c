// FUN_020121ac - readable. matched: src/arm9/FUN_020121ac.c
/* Allocate from an expanded heap head (align >= 0) or tail (align < 0) after 4-byte size rounding. */
#include "psz_sdk_arm_v4.h"

s32 NNS_FndAllocFromExpHeapEx(s32 *heap, s32 byte_size, s32 alignment)
{
    if (!byte_size)
        byte_size = 1;
    byte_size = (byte_size + 3) & ~3;
    if (alignment >= 0)
        return NNS_V4_FndAllocFromExpHead(heap, byte_size, alignment);
    return NNS_V4_FndAllocFromExpTail(heap, byte_size, -alignment);
}
