// FUN_02012890 - readable. matched: src/arm9/FUN_02012890.c
/* Initialize a NitroSystem generic allocator interface backed by a unit heap. */
#include <psz_sdk_arm.h>

NnsFndAllocator *NNS_FndInitAllocatorForUnitHeap(NnsFndAllocator *allocator, void *unit_heap, u32 heap_param)
{
    allocator->func_table = g_NnsFndUnitAllocFuncs;
    allocator->heap = unit_heap;
    allocator->heap_param1 = heap_param;
    allocator->heap_param2 = 0;
    return allocator;
}
