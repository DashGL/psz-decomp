// FUN_0200f1f4 - readable. matched: src/arm9/FUN_0200f1f4.c
/* Record the current sound heap frame state and push a new section, returning the saved hierarchy level. */
#include <psz_sdk_arm.h>

s32 NNS_SndHeapSaveState(NnsSndHeap *snd_heap)
{
    if (!NNS_FndRecordStateForFrmHeap(snd_heap->frm_heap, snd_heap->section_list.num_objects))
        return NNS_SND_HEAP_SAVE_FAIL;
    if (NNSi_SndHeapNewSection(snd_heap))
        return snd_heap->section_list.num_objects - 1;
    NNS_FndLoadStateForFrmHeap(snd_heap->frm_heap, 0);
    return NNS_SND_HEAP_SAVE_FAIL;
}
