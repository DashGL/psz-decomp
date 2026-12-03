// FUN_02012454 - readable. matched: src/arm9/FUN_02012454.c
/* Allocate from a frame heap head (align >= 0) or tail (align < 0) after 4-byte size rounding. */
#include "psz_sdk_arm_v4.h"

u32 NNS_FndAllocFromFrmHeapEx(u32 *heap, u32 byte_size, s32 alignment)
{
    u32 *frm_head;
    u32 aligned_size;

    if (!byte_size)
        byte_size = 1;
    aligned_size = (byte_size + 3) & ~3u;
    frm_head = NNS_V4_FRM_HEAP_TO_HEAD(heap);
    if (alignment >= 0)
        return NNS_V4_FndAllocFromFrmHeapHead(frm_head, aligned_size, alignment);
    return NNS_V4_FndAllocFromFrmHeapTail(frm_head, aligned_size, -alignment);
}
