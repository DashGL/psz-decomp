// FUN_020207f0 - readable. matched: src/arm9/FUN_020207f0.c
/* Allocate an aligned region from a linked-list VRAM free list, splitting any leading padding. */
#include "psz_nns_arm_v4.h"

u32 NNSi_GfdAllocLnkVramAligned(NnsGfdLnkVramBlock4 **head, NnsGfdLnkVramBlock4 **free_head, u32 *out_addr, u32 byte_size, u32 alignment)
{
    u32 aligned_addr, total_used, lead_pad;
    NnsGfdLnkVramBlock4 *match = 0;
    NnsGfdLnkVramBlock4 *cursor = *head;

    do {
        while (cursor) {
            if (alignment > 1) {
                aligned_addr = (cursor->addr + (alignment - 1)) & ~(alignment - 1);
                lead_pad = aligned_addr - cursor->addr;
                total_used = byte_size + lead_pad;
            } else {
                aligned_addr = cursor->addr;
                lead_pad = 0;
                total_used = byte_size;
            }
            if (cursor->size >= total_used) {
                match = cursor;
                break;
            }
            cursor = cursor->next;
        }
        if (!match)
            break;
        if (lead_pad) {
            NnsGfdLnkVramBlock4 *pad_node = *free_head;

            if (pad_node)
                *free_head = pad_node->next;
            if (!pad_node)
                break;
            pad_node->addr = match->addr;
            pad_node->size = lead_pad;
            pad_node->prev = 0;
            pad_node->next = 0;
            if (*head)
                (*head)->prev = pad_node;
            pad_node->next = *head;
            pad_node->prev = 0;
            *head = pad_node;
        }
        match->size -= total_used;
        match->addr += total_used;
        if (!match->size) {
            NnsGfdLnkVramBlock4 *after = match->next;
            NnsGfdLnkVramBlock4 *before = match->prev;

            if (before)
                before->next = after;
            else
                *head = after;
            if (after)
                after->prev = before;
            if (*free_head)
                (*free_head)->prev = match;
            match->next = *free_head;
            match->prev = 0;
            *free_head = match;
        }
        *out_addr = aligned_addr;
        return 1;
    } while (0);
    *out_addr = 0;
    return 0;
}
