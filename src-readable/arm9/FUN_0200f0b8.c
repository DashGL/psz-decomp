// FUN_0200f0b8 - readable. matched: src/arm9/FUN_0200f0b8.c
/* Clear all sections of a sound heap and destroy its underlying NitroSystem frame heap. */
#include <psz_sdk_arm.h>

void NNS_SndHeapDestroy(NnsSndHeap *snd_heap)
{
    NNS_SndHeapClear(snd_heap);
    NNS_FndDestroyFrmHeap(snd_heap->frm_heap);
}
