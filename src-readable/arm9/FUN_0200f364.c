// FUN_0200f364 - readable. matched: src/arm9/FUN_0200f364.c
/* Allocate a new section descriptor from the backing frame heap and append it to the sound heap. */
#include <psz_sdk_arm.h>

u32 NNSi_SndHeapNewSection(NnsSndHeap *snd_heap)
{
    NnsFndList *section = NNS_FndAllocFromFrmHeapEx(snd_heap->frm_heap,
        NNS_SND_HEAP_SECTION_SIZE, NNS_SND_HEAP_SECTION_ALIGN);

    if (!section)
        return 0;
    NNSi_SndHeapInitSection(section);
    NNS_FndAppendListObject(&snd_heap->section_list, section);
    return 1;
}
