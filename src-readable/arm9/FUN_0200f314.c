// FUN_0200f314 - readable. matched: src/arm9/FUN_0200f314.c
/* Return the current save-state nesting level of an NNS_SndHeap (section count minus one). */
#include "psz_sdk_arm_v4.h"

s32 NNS_SndHeapGetCurrentLevel(NnsV4SndHeap *heap)
{
    return SDK_V4_S32(heap->section_list.num_objects) - 1;
}
