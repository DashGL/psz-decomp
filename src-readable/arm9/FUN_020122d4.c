// FUN_020122d4 - readable. matched: src/arm9/FUN_020122d4.c
/* Initialize a NitroSystem frame heap header and reset its head, tail, and saved-state pointers. */
#include <psz_sdk_arm_v2.h>

NnsV2FndFrmHeap *NNSi_FndInitFrmHeap(NnsV2FndFrmHeap *frm_heap, void *end_addr, u32 opt_flag)
{
    NNSi_FndInitHeapHead(&frm_heap->header, NNS_FND_FRM_HEAP_SIG, frm_heap + 1, end_addr, opt_flag);
    frm_heap->head_alloc = frm_heap->header.heap_start;
    frm_heap->tail_alloc = frm_heap->header.heap_end;
    frm_heap->state_stack = 0;
    return frm_heap;
}
