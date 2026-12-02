// FUN_02012448 - readable. matched: src/arm9/FUN_02012448.c
/* Destroy a NitroSystem frame heap by unregistering it from the heap hierarchy. */
#include <psz_sdk_arm.h>

void NNS_FndDestroyFrmHeap(void *frm_heap)
{
    NNSi_FndFinalizeHeap(frm_heap);
}
