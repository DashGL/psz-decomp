// FUN_020122c4 - readable. matched: src/arm9/FUN_020122c4.c
/* Set the current group ID / allocation tag on an expanded heap and return the previous value. */
#include <psz_sdk_arm.h>

u16 NNS_FndSetAllocModeForExpHeap(NnsFndExpHeap *exp_heap, u16 new_group_id)
{
    u16 prev_group_id = exp_heap->group_id;

    exp_heap->group_id = new_group_id;
    return prev_group_id;
}
