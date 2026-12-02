// FUN_020121a0 - readable. matched: src/arm9/FUN_020121a0.c
/* Destroy a NitroSystem expanded heap by unregistering it from the heap hierarchy. */
#include <psz_sdk_arm.h>

void NNS_FndDestroyExpHeap(void *exp_heap)
{
    NNSi_FndFinalizeHeap(exp_heap);
}
