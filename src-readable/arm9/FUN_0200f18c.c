// FUN_0200f18c - readable. matched: src/arm9/FUN_0200f18c.c
/* Allocate a 32-byte-aligned block with a 32-byte dispose header from an NNS_SndHeap's current section. */
#include "psz_sdk_arm_v4.h"

void *NNS_SndHeapAlloc(void *heap_ptr, u32 byte_size, void (*dispose_cb)(void), void *data1, u32 data2)
{
    NnsV4SndHeap *heap = heap_ptr;
    u32 aligned_total = ((byte_size + NNS_V4_SND_HEAP_ALIGN_MASK) & ~NNS_V4_SND_HEAP_ALIGN_MASK)
        + NNS_V4_SND_HEAP_HDR_SIZE;
    NnsV4SndHeapBlock *blk = SDK_V4_PTR(NNS_FndAllocFromFrmHeapEx(
        SDK_V4_PTR(heap->frm_heap), aligned_total, NNS_V4_SND_HEAP_HDR_SIZE));
    void *cur_section;

    if (!blk)
        return 0;
    cur_section = NNS_V4_FndGetPrevListObject(&heap->section_list, 0);
    blk->size = byte_size;
    blk->callback = SDK_V4_PTR(dispose_cb);
    blk->data1 = SDK_V4_U32(data1);
    blk->data2 = data2;
    NNS_V4_FndAppendListObject(cur_section, blk);
    return blk->payload;
}
