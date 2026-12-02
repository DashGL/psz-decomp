// FUN_020832f8 - readable. matched: src/arm9/FUN_020832f8.c
/* Store an exit link byte in cell->exits[dir_idx] when dir_idx is in [0, 4). */
#include <psz_save.h>

void RoomGridCell_SetExit(RoomGridCell *cell, s32 dir_idx, u32 exit_val)
{
    if (dir_idx >= 0 && dir_idx < AREA_ROOM_EXIT_COUNT)
        cell->exits[dir_idx] = exit_val;
}
