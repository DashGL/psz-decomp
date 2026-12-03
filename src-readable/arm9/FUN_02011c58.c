// FUN_02011c58 - readable. matched: src/arm9/FUN_02011c58.c
/* Remove a NitroSystem heap handle from its parent heap list during heap teardown. */
#include "psz_sdk_arm_v4.h"

void NNSi_FndDisposeHeap(void *heap_handle)
{
    void *parent_list = NNS_V4_FndFindParentHeapList(heap_handle);

    NNS_V4_FndRemoveListObject(parent_list, heap_handle);
}
