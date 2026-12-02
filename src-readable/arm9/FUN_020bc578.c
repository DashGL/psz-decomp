// FUN_020bc578 - readable. matched: src/arm9/FUN_020bc578.c
/* Allocate the archive payload buffer from arc->heap (if set) or global aligned heap. */
#include <psz_core.h>

#define Heap_AllocAligned FUN_020c13c8
#define psz_new_aligned   FUN_020ba8bc
extern void *FUN_020c13c8(void *heap, u32 size, u32 align);
extern void *FUN_020ba8bc(u32 size, u32 align);

void NARC_AllocBuffer(NARCArchive *arc, u32 size, u32 align)
{
    void *heap;

    if (!arc->owns_buf)
        return;
    heap = arc->heap;
    if (heap)
        arc->data_buf = Heap_AllocAligned(heap, size, align);
    else
        arc->data_buf = psz_new_aligned(size, align);
}
