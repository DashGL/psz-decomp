// FUN_0200f3c0 - readable. matched: src/arm9/FUN_0200f3c0.c
/* Return 1 if the NNS sound heap check returns zero, else 0. */
#include "psz_arm_tail_v1.h"

u32 NNS_SndHeapIsEmpty(void *heap_a, void *heap_b)
{
    return AT1_BOOL(NNSi_SndHeapCheckEmpty(heap_a, heap_b) == 0);
}
