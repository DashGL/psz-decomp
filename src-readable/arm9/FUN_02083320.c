// FUN_02083320 - readable. matched: src/arm9/FUN_02083320.c
/* Initialize all 70 cells of a 7x10 RoomGrid plus its trailing sentinel cell. */
#include <psz_save.h>

RoomGrid *RoomGrid_Init(RoomGrid *grid)
{
    RoomGridCell *sentinel_ptr = &grid->sentinel;
    RoomGridCell *cursor = grid->cells;

    do {
        RoomGridCell_Init(cursor);
        cursor++;
    } while (cursor < sentinel_ptr);
    RoomGridCell_Init(sentinel_ptr);
    grid->sentinel.flags |= ROOM_GRID_SENTINEL_BIT;
    return grid;
}
