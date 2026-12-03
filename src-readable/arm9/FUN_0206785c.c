// FUN_0206785c - readable. matched: src/arm9/FUN_0206785c.c
/* Insert a freed OSHeapCell into an address-sorted free list, coalescing adjacent neighbors. */
#include "psz_nitro_arm_v5.h"

OSHeapCell *OSi_InsertCellToFreeList(OSHeapCell *list, OSHeapCell *cell)
{
    OSHeapCell *prev_cell;
    OSHeapCell *next_cell;
    for (next_cell = list, prev_cell = 0; next_cell; prev_cell = next_cell, next_cell = next_cell->next) {
        if (cell <= next_cell)
            break;
    }
    cell->prev = prev_cell;
    cell->next = next_cell;
    if (next_cell) {
        next_cell->prev = cell;
        if (N5_CELL_END(cell) == N5_CHAR_PTR(next_cell)) {
            cell->size += next_cell->size;
            next_cell = next_cell->next;
            cell->next = next_cell;
            if (next_cell)
                next_cell->prev = cell;
        }
    }
    if (prev_cell) {
        prev_cell->next = cell;
        if (N5_CELL_END(prev_cell) == N5_CHAR_PTR(cell)) {
            prev_cell->size += cell->size;
            prev_cell->next = next_cell;
            if (next_cell)
                next_cell->prev = prev_cell;
        }
        return list;
    }
    return cell;
}
