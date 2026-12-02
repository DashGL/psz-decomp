// FUN_02012488 - readable. matched: src/arm9/FUN_02012488.c
/* Free head allocations, tail allocations, or both on a frame heap according to the mode flags. */
#include <psz_sdk_arm.h>

void NNS_FndFreeToFrmHeap(NnsFndFrmHeap *frm_heap, u32 free_mode)
{
    if (free_mode & NNS_FND_FRM_HEAP_FREE_HEAD)
        NNSi_FndFrmHeapFreeHead(frm_heap);
    if (free_mode & NNS_FND_FRM_HEAP_FREE_TAIL)
        NNSi_FndFrmHeapFreeTail(frm_heap);
}
