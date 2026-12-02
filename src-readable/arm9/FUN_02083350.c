// FUN_02083350 - readable. matched: src/arm9/FUN_02083350.c
/* Return the 28-byte cell at (col, row) in the 7x10 room grid, or the sentinel cell if out of bounds. */
#include <psz_gameplay_v2.h>

RoomGridCellV2 *RoomGrid_GetCell(RoomGridV2 *grid, s32 col_idx, s32 row_idx)
{
    if (col_idx >= 0 && col_idx < ROOM_GRID_COLS && row_idx >= 0 && row_idx < ROOM_GRID_ROWS)
        return &grid->rows[row_idx][col_idx];
    return &grid->sentinel;
}
