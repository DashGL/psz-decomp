// FUN_02011c9c - readable. matched: src/arm9/FUN_02011c9c.c
/* Unlink a memory block from an expanded-heap doubly-linked block list and return its predecessor. */
#include <psz_sdk_arm.h>

NnsFndExpMBlock *NNSi_FndExpHeapRemoveMBlock(NnsFndExpMBlockList *block_list, NnsFndExpMBlock *mblock)
{
    NnsFndExpMBlock *prev_blk = mblock->prev;
    NnsFndExpMBlock *next_blk = mblock->next;

    if (prev_blk)
        prev_blk->next = next_blk;
    else
        block_list->head = next_blk;
    if (next_blk)
        next_blk->prev = prev_blk;
    else
        block_list->tail = prev_blk;
    return prev_blk;
}
