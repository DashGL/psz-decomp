// FUN_02012554 - readable. matched: src/arm9/FUN_02012554.c
/* Pop and return the head block from a unit heap's singly-linked free block list. */
#include <psz_sdk_arm.h>

void *NNSi_FndUnitHeapPopMemBlock(void ***list_head)
{
    void **popped_blk = *list_head;

    if (popped_blk)
        *list_head = *popped_blk;
    return popped_blk;
}
