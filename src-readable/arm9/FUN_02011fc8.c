// FUN_02011fc8 - readable. matched: src/arm9/FUN_02011fc8.c
/* Search an NNS_Fnd ExpHeap free list from tail using align-down best/first-fit and split the selected block. */
#include "psz_arm_tail_v1.h"

int NNSi_FndAllocFromExpTail(At1NnsFndExpHeap *heap, u32 len, u32 align)
{
    u16 feature_bit = heap->feature_flags & 1;
    At1NnsFndExpBlock *node = heap->free_tail;
    int first_fit = feature_bit == 0;
    At1NnsFndExpBlock *found = 0;
    int best_size = -1;
    u32 best_off = 0;

    if (node) {
        do {
            u32 base = AT1_U32(node) + NNS_FND_EXPHEAP_BLOCK_HDR_SIZE;
            u32 block_size = node->block_size;
            u32 aligned_off = (block_size + base - len) & ~(align - 1);
            if (AT1_INT(aligned_off - base) >= 0 && best_size > block_size) {
                found = node;
                best_size = block_size;
                best_off = aligned_off;
                if (first_fit || block_size == len)
                    break;
            }
            node = node->prev;
        } while (node);
    }
    if (!found)
        return 0;
    return AT1_FND_CALL_ALLOC_USED(&heap->free_head, found, best_off, len, 1);
}
