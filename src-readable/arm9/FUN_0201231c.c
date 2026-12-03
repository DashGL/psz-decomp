// FUN_0201231c - readable. matched: src/arm9/FUN_0201231c.c
/* Allocate an aligned block from the head of a frame heap, optionally zero-filling when OPT_ZERO_CLEAR is set. */
#include "psz_sdk_arm_v4.h"

u32 NNSi_FndAllocFromFrmHeapHead(u32 *heap_head, u32 byte_size, u32 alignment)
{
    u32 *head_ptr = heap_head;
    u32 cur_head = head_ptr[0];
    u32 aligned_addr = ~(alignment - 1) & ((alignment - 1) + cur_head);
    u32 new_head = byte_size + aligned_addr;

    if (new_head > head_ptr[1])
        return 0;
    {
        u32 clear_len = new_head - cur_head;
        u32 opt_flags = SDK_V4_U32(SDK_V4_U8(head_ptr[-1]));
        if (opt_flags & 1)
            NNS_V4_MI_FILL32(0, cur_head, clear_len);
    }
    head_ptr[0] = new_head;
    return aligned_addr;
}
