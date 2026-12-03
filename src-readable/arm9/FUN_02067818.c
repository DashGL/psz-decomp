// FUN_02067818 - readable. matched: src/arm9/FUN_02067818.c
/* Append a heap cell node to the tail of a doubly-linked OS heap cell list. */
#include <psz_nitro_arm_v2.h>

OSHeapCell *OSi_AppendCell(OSHeapCell *prev_cell, OSHeapCell *new_cell)
{
    new_cell->prev = prev_cell;
    new_cell->next = 0;
    if (prev_cell)
        prev_cell->next = new_cell;
    return new_cell;
}
