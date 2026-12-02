// FUN_020c133c - readable. matched: src/arm9/FUN_020c133c.c
/* Allocate backing memory and initialize an NNS_Fnd ExpHeap wrapper with a unique group ID. */
#include <psz_engine_v3.h>

ExpHeapWrapper *ExpHeapWrap_Ctor(ExpHeapWrapper *wrap, u32 size)
{
    wrap->vtbl = g_ExpHeapVtbl;
    wrap->raw_buf = psz_alloc_aligned_ex(size, EXPHEAP_ALIGN_DEFAULT);
    wrap->heap_handle = NNS_FndCreateExpHeapEx(wrap->raw_buf, size, 0);
    NNS_FndInitAllocatorForExpHeap(wrap->allocator, wrap->heap_handle, EXPHEAP_ALIGN_DEFAULT);
    wrap->group_id = g_ExpHeapNextGroupId;
    ++g_ExpHeapNextGroupId;
    NNS_FndSetGroupIDForExpHeap(wrap->heap_handle, wrap->group_id);
    return wrap;
}
