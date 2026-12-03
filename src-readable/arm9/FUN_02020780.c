// FUN_02020780 - readable. matched: src/arm9/FUN_02020780.c
/* Pop a node from the VRAM block pool and prepend a new free block to the list. */
#include "psz_nns_arm_v3.h"
#pragma opt_dead_assignments off

s32 NNSi_GfdAddNewFreeBlock(NnsGfdLnkVramBlock3 **head, NnsGfdLnkVramBlock3 **free_head, u32 addr, u32 size)
{
    NnsGfdLnkVramBlock3 *node = *free_head;

    if (node)
        *free_head = node->next;
    if (node) {
        node->addr = addr;
        node->size = size;
        node->prev = 0;
        node->next = 0;
        if (*head)
            (*head)->prev = node;
        node->next = *head;
        node->prev = 0;
        *head = node;
        return 1;
    }
    return 0;
}
