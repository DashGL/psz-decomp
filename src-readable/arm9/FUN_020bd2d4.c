// FUN_020bd2d4 - readable. matched: src/arm9/FUN_020bd2d4.c
/* Allocate aligned memory from the active DWC session's private ExpHeap when available. */
#include <psz_engine_v4.h>

void *DwcSession_AllocFromHeap(void *unused_tag, u32 size, s32 align)
{
    DwcSession *active = g_DwcGlobals.session;
    void *block = 0;

    if (active) {
        void *private_heap = active->dwc_heap;

        if (private_heap)
            block = ExpHeapWrap_Alloc(private_heap, size, align);
    }
    return block;
}
