// FUN_02011bdc - readable. matched: src/arm9/FUN_02011bdc.c
/* Initialize a NitroSystem Foundation heap header and link it into its parent or root heap list. */
#include <psz_sdk_arm_v3.h>

u32 NNSi_FndInitHeapHead(NnsV3FndHeapHead *heap, u32 signature, u32 heap_start, u32 heap_end, u16 opt_flag)
{
    void *parent_list;

    heap->signature = signature;
    heap->heap_start = heap_start;
    heap->heap_end = heap_end;
    NNS_V3_HEAP_CLEAR_ATTR(heap);
    heap->opt_flag = opt_flag;
    NNS_FndInitList(&heap->child_list, 4);
    if (!g_NnsFndRootListInited) {
        NNS_FndInitList(&g_NnsFndRootList, 4);
        g_NnsFndRootListInited = 1;
    }
    parent_list = NNSi_FndFindListContainingHeap(heap);
    return NNS_FndAppendListObject(parent_list, heap);
}
