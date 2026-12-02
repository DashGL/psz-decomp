// FUN_02012218 - readable. matched: src/arm9/FUN_02012218.c
/* Sum the payload sizes of all free blocks currently linked in an expanded heap. */
#include <psz_sdk_arm.h>

u32 NNS_FndGetTotalFreeSizeForExpHeap(NnsFndExpHeap *exp_heap)
{
    NnsFndExpMBlock *cur_blk = exp_heap->free_list.head;
    u32 free_bytes = 0;

    while (cur_blk) {
        free_bytes += cur_blk->size;
        cur_blk = cur_blk->next;
    }
    return free_bytes;
}
