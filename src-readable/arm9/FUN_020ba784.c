// FUN_020ba784 - readable. matched: src/arm9/FUN_020ba784.c
/* Partition main RAM arena into the 24 KiB small heap and the primary expanded heap. */
#include <psz_engine_v4.h>

void HeapSys_InitMainArenas(void)
{
    u32 arena_lo = ENG4_HEAP_ALIGN_UP(OS_GetMainArenaLo(0));
    u32 total_bytes = ENG4_HEAP_ALIGN_DOWN(OS_GetMainArenaHi(0)) - arena_lo;
    void *heap_handle;

    g_HeapArena.total_size = total_bytes;
    heap_handle = NNS_FndCreateExpHeapEx(arena_lo, HEAP_SMALL_ARENA_SIZE, 0);
    g_HeapArena.small_heap = heap_handle;
    NNS_FndInitAllocatorForExpHeap(&g_SmallHeapAlloc, heap_handle, HEAP_DEFAULT_ALIGN);
    heap_handle = NNS_FndCreateExpHeapEx(
        arena_lo + HEAP_SMALL_ARENA_SIZE, total_bytes - HEAP_SMALL_ARENA_SIZE, 0);
    g_HeapArena.main_heap = heap_handle;
    NNS_FndInitAllocatorForExpHeap(&g_MainHeapAlloc, heap_handle, HEAP_DEFAULT_ALIGN);
}
