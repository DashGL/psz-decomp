// FUN_02011b4c - readable. matched: src/arm9/FUN_02011b4c.c
/* Recursively find the deepest heap in a heap tree whose memory range contains the given address. */
#include <psz_sdk_arm.h>

NnsFndHeapHead *NNSi_FndFindContainHeap(NnsFndList *heap_list, u32 target_addr)
{
    NnsFndHeapHead *cur_heap = NNS_FndGetNextListObject(heap_list, 0);

    while (cur_heap) {
        if (cur_heap->heap_start <= target_addr && target_addr < cur_heap->heap_end) {
            NnsFndHeapHead *nested_heap = NNSi_FndFindContainHeap(&cur_heap->child_list, target_addr);
            return nested_heap ? nested_heap : cur_heap;
        }
        cur_heap = NNS_FndGetNextListObject(heap_list, cur_heap);
    }
    return 0;
}
