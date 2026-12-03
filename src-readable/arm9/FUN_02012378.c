// FUN_02012378 - readable. matched: src/arm9/FUN_02012378.c
/* Allocate an aligned block from the tail of a frame heap, optionally zero-filling when OPT_ZERO_CLEAR is set. */
#include "psz_sdk_arm_v4.h"

u32 NNSi_FndAllocFromFrmHeapTail(u32 *heap_head, u32 byte_size, u32 alignment)
{
    u32 *head_ptr = heap_head;
    u32 cur_tail = head_ptr[1];
    u32 align_mask = alignment - 1;
    u32 raw_start = cur_tail - byte_size;
    u32 aligned_addr = ~align_mask & raw_start;

    if (aligned_addr < head_ptr[0])
        return 0;
    {
        u32 clear_len = cur_tail - aligned_addr;
        u32 opt_flags = SDK_V4_U32(SDK_V4_U8(head_ptr[-1]));
        if (opt_flags & 1)
            NNS_V4_MI_FILL32(0, aligned_addr, clear_len);
    }
    head_ptr[1] = aligned_addr;
    return aligned_addr;
}
