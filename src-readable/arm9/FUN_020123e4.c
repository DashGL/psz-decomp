// FUN_020123e4 - readable. matched: src/arm9/FUN_020123e4.c
/* Reset a frame heap's tail allocation pointer and update all saved state snapshots to match. */
#include <psz_sdk_arm.h>

void NNSi_FndFrmHeapFreeTail(NnsFndFrmHeap *frm_heap)
{
    NnsFndFrmHeapState *cur_state = frm_heap->state_stack;

    while (cur_state) {
        cur_state->tail_alloc = frm_heap->header.heap_end;
        cur_state = cur_state->prev_state;
    }
    frm_heap->tail_alloc = frm_heap->header.heap_end;
}
