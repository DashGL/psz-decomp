// FUN_0209945c - readable. matched: src/arm9/FUN_0209945c.c
/* Allocate an aligned block from the global NPC pool heap when the heap pointer is initialized. */
#include <psz_ui_v5.h>

void *NpcPool_AllocAligned(u32 byte_len, s32 align)
{
    void **heap_holder = g_NpcPoolHeapPtr;

    if (heap_holder && *heap_holder)
        return Heap_AllocAligned(*heap_holder, byte_len, align);
    return 0;
}
