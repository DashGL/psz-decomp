// FUN_020209b4 - readable. matched: src/arm9/FUN_020209b4.c
/* Merge a freed VRAM range with adjacent free nodes and insert it into the free list. */
#include "psz_nns_arm_v4.h"

u32 NNSi_GfdFreeLnkVram(NnsGfdLnkVramBlock4 **head, NnsGfdLnkVramBlock4 **free_head, u32 start_addr, u32 byte_size)
{
    u32 merged_range[2];
    NnsGfdLnkVramBlock4 *block;
    NnsGfdLnkVramBlock4 *prev_head;

    merged_range[0] = start_addr;
    merged_range[1] = start_addr + byte_size;
    NNSi_GfdMergeFreeBlockRange(head, free_head, merged_range);
    block = *free_head;
    if (block)
        *free_head = block->next;
    if (!block)
        return 0;
    block->addr = merged_range[0];
    block->size = merged_range[1] - merged_range[0];
    block->prev = 0;
    block->next = 0;
    prev_head = *head;
    if (prev_head)
        prev_head->prev = block;
    block->next = *head;
    block->prev = 0;
    *head = block;
    return 1;
}
