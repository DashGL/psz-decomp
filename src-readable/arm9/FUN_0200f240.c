// FUN_0200f240 - readable. matched: src/arm9/FUN_0200f240.c
/* Roll a sound heap back to a saved state level, invoking dispose callbacks on popped group entries. */
#include "psz_arm9_final_a.h"

void FaSndHeap_LoadState(FaSndHeapBlock *heap, int target_level)
{
    void *section;
    u32 did_dispose;
    FaSndDisposeNode *node;

    node = 0;
    did_dispose = 0;
    if (!target_level) {
        FaSndHeap_Clear(heap);
        return;
    }
    while (target_level < heap->level_count) {
        section = FaNnsList_GetNext(&heap->group_list_head, 0);
        for (node = FaNnsList_GetNext(section, node); node; node = FaNnsList_GetNext(section, node)) {
            if (node->cb) {
                node->cb(node->payload, node->block_size, node->data1, node->data2);
                did_dispose = 1;
            }
        }
        FaNnsList_Remove(&heap->group_list_head, section);
    }
    FaNnsHeap_LoadState(heap->heap_handle, target_level);
    if (did_dispose)
        FaSndHeap_InvalidateCache();
    FaNnsHeap_SaveState(heap->heap_handle, heap->level_count);
    FaSndHeap_AfterClear(heap);
}
