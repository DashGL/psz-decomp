// FUN_0200f0d0 - readable. matched: src/arm9/FUN_0200f0d0.c
/* Clear all sections of an NNS_SndHeap, invoking dispose callbacks, resetting the frame heap, and recreating section 0. */
#include "psz_sdk_arm_v4.h"

void NNS_SndHeapClear(NnsV4SndHeap *heap)
{
    void *section;
    s32 had_callback = 0;

    section = NNS_V4_FndGetPrevListObject(&heap->section_list, 0);
    while (section) {
        NnsV4SndHeapBlock *blk = NNS_V4_FndGetPrevListObject(section, 0);
        while (blk) {
            if (blk->callback) {
                blk->callback(blk->payload, blk->size, blk->data1, blk->data2);
                had_callback = 1;
            }
            blk = NNS_V4_FndGetPrevListObject(section, blk);
        }
        NNS_V4_FndRemoveListObject(&heap->section_list, section);
        section = NNS_V4_FndGetPrevListObject(&heap->section_list, 0);
    }
    NNS_V4_FndFreeToFrmHeap(heap->frm_heap, 3);
    if (had_callback)
        NNS_V4_SndArcClearAllCache();
    NNS_V4_SndHeapCreateSection(heap);
}
