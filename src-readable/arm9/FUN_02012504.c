// FUN_02012504 - readable. matched: src/arm9/FUN_02012504.c
/* Restore a frame heap's head and tail allocation cursors to the most recent or tagged saved state. */
#include <psz_sdk_arm.h>

s32 NNS_FndLoadStateForFrmHeap(NnsFndFrmHeap *frm_heap, u32 tag_name)
{
    NnsFndFrmHeapState *saved_state = frm_heap->state_stack;

    if (tag_name && saved_state) {
        do {
            if (saved_state->tag_name == tag_name)
                break;
            saved_state = saved_state->prev_state;
        } while (saved_state);
    }
    if (!saved_state)
        return 0;
    frm_heap->head_alloc = saved_state->head_alloc;
    frm_heap->tail_alloc = saved_state->tail_alloc;
    frm_heap->state_stack = saved_state->prev_state;
    return 1;
}
