// FUN_02020644 - readable. matched: src/arm9/FUN_02020644.c
/* Merge any linked-list VRAM free blocks adjacent to [range[0], range[1]] back into the pool. */
#include "psz_nns_arm_v4.h"

u32 NNSi_GfdMergeFreeBlockRange(NnsGfdLnkVramBlock4 **head, NnsGfdLnkVramBlock4 **free_head, u32 *range)
{
    NnsGfdLnkVramBlock4 *cur = *head;
    NnsGfdLnkVramBlock4 *next_node, *link_next, *link_prev;
    u32 merged = 0;
    u32 block_start;

    while (cur) {
        block_start = cur->addr;
        next_node = cur->next;
        if (block_start == range[1]) {
            merged |= 1;
            range[1] = block_start + cur->size;
            link_prev = cur->prev;
            link_next = cur->next;
            if (link_prev)
                link_prev->next = link_next;
            else
                *head = link_next;
            if (link_next)
                link_next->prev = link_prev;
            if (*free_head)
                (*free_head)->prev = cur;
            cur->next = *free_head;
            cur->prev = 0;
            *free_head = cur;
        }
        block_start = cur->addr;
        if (range[0] == block_start + cur->size) {
            NnsGfdLnkVramBlock4 *tail_next, *tail_prev;

            range[0] = block_start;
            tail_prev = cur->prev;
            tail_next = cur->next;
            if (tail_prev)
                tail_prev->next = tail_next;
            else
                *head = tail_next;
            if (tail_next)
                tail_next->prev = tail_prev;
            if (*free_head)
                (*free_head)->prev = cur;
            cur->next = *free_head;
            cur->prev = 0;
            *free_head = cur;
            merged |= 1;
        }
        cur = next_node;
    }
    return merged;
}
