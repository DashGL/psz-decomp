// FUN_02011f14 - readable. matched: src/arm9/FUN_02011f14.c
/* Search an NNS_Fnd ExpHeap free list from head using first/best-fit alignment and split the selected block. */
#include "psz_arm_tail_v1.h"

int NNSi_FndAllocFromExpHead(At1NnsFndExpHeap *heap, u32 len, u32 align)
{
    At1NnsFndExpBlock *node = heap->free_head;
    u16 feature_bit = heap->feature_flags & 1;
    int first_fit = feature_bit == 0;
    At1NnsFndExpBlock *found = 0;
    int best_size = -1;
    u32 best_off = 0;

    if (node) {
        do {
            u32 base = AT1_U32(node) + NNS_FND_EXPHEAP_BLOCK_HDR_SIZE;
            u32 align_mask = align - 1;
            u32 aligned_off = (align_mask + base) & ~align_mask;
            u32 delta = aligned_off - base;
            u32 block_size = node->block_size;
            if (block_size >= len + delta && best_size > block_size) {
                found = node;
                best_size = block_size;
                best_off = aligned_off;
                if (first_fit || block_size == len)
                    break;
            }
            node = node->next;
        } while (node);
    }
    if (!found)
        return 0;
    return AT1_FND_CALL_ALLOC_USED(&heap->free_head, found, best_off, len, 0);
}
