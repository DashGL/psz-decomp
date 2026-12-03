// FUN_02067834 - readable. matched: src/arm9/FUN_02067834.c
/* Unlink a heap cell node from a doubly-linked OS heap cell list and return the updated head. */
#include <psz_nitro_arm_v2.h>

OSHeapCell *OSi_RemoveCell(OSHeapCell *head_cell, OSHeapCell *target_cell)
{
    OSHeapCell *before = target_cell->prev;

    if (before)
        before->next = target_cell->next;

    if (!target_cell->next)
        head_cell = target_cell->prev;
    else
        target_cell->next->prev = target_cell->prev;

    return head_cell;
}
