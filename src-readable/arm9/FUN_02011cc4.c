// FUN_02011cc4 - readable. matched: src/arm9/FUN_02011cc4.c
/* Insert a memory block after the given predecessor (or at the head if NULL) in an expanded-heap list. */
#include <psz_sdk_arm.h>

NnsFndExpMBlock *NNSi_FndExpHeapInsertMBlock(NnsFndExpMBlockList *block_list,
    NnsFndExpMBlock *mblock, NnsFndExpMBlock *prev_blk)
{
    NnsFndExpMBlock *next_blk;

    mblock->prev = prev_blk;
    if (prev_blk) {
        next_blk = prev_blk->next;
        prev_blk->next = mblock;
    } else {
        next_blk = block_list->head;
        block_list->head = mblock;
    }
    mblock->next = next_blk;
    if (next_blk)
        next_blk->prev = mblock;
    else
        block_list->tail = mblock;
    return mblock;
}
