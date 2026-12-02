// FUN_0200f330 - readable. matched: src/arm9/FUN_0200f330.c
/* Initialize a sound heap header around a backing frame heap and create its root section. */
#include <psz_sdk_arm.h>

u32 NNSi_SndHeapInit(NnsSndHeap *snd_heap, void *frm_heap)
{
    NNS_FndInitList(&snd_heap->section_list, NNS_SND_HEAP_LINK_OFFSET);
    snd_heap->frm_heap = frm_heap;
    return NNSi_SndHeapNewSection(snd_heap) != 0;
}
