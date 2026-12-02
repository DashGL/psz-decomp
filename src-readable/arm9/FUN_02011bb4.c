// FUN_02011bb4 - readable. matched: src/arm9/FUN_02011bb4.c
/* Return the child heap list of the heap enclosing the target address, or the global root heap list. */
#include <psz_sdk_arm.h>

NnsFndList *NNSi_FndFindListContainHeap(u32 target_addr)
{
    NnsFndList *root_list = &g_NnsFndRootHeapList;
    NnsFndHeapHead *parent_heap = NNSi_FndFindContainHeap(root_list, target_addr);

    return parent_heap ? &parent_heap->child_list : root_list;
}
