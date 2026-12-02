// FUN_020123d0 - readable. matched: src/arm9/FUN_020123d0.c
/* Reset a frame heap's head allocation pointer to heap start and discard its saved state stack. */
#include <psz_sdk_arm.h>

void NNSi_FndFrmHeapFreeHead(NnsFndFrmHeap *frm_heap)
{
    frm_heap->head_alloc = frm_heap->header.heap_start;
    frm_heap->state_stack = 0;
}
