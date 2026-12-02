// FUN_02012828 - readable. matched: src/arm9/FUN_02012828.c
/* Allocator callback that allocates a block from a unit heap when the requested size fits. */
#include <psz_sdk_arm.h>

void *NNSi_FndAllocFromUnitHeapAllocator(NnsFndAllocator *allocator, u32 req_size)
{
    NnsFndUnitHeapHeadView *unit_heap = allocator->heap;

    if (req_size > unit_heap->unit_size)
        return 0;
    return NNS_FndAllocFromUnitHeap(unit_heap);
}
