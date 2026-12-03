// FUN_020124b4 - readable. matched: src/arm9/FUN_020124b4.c
/* Save the current head and tail pointers of a frame heap onto its internal state stack. */
#include <psz_sdk_arm_v2.h>

u32 NNS_FndRecordStateForFrmHeap(NnsV2FndFrmHeap *frm_heap, u32 tag_name)
{
    u32 prev_head = frm_heap->head_alloc;
    NnsV2FndFrmHeapState *state = NNSi_FndFrmHeapAllocFromHead(
        &frm_heap->head_alloc, NNS_FND_FRM_HEAP_STATE_SIZE, NNS_FND_FRM_HEAP_STATE_ALIGN);

    if (!state)
        return 0;
    state->tag_name = tag_name;
    state->head_alloc = prev_head;
    state->tail_alloc = frm_heap->tail_alloc;
    state->prev_state = frm_heap->state_stack;
    frm_heap->state_stack = state;
    return 1;
}
