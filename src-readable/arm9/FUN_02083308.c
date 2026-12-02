// FUN_02083308 - readable. matched: src/arm9/FUN_02083308.c
/* Return the signed exit link stored in cell->exits[dir_idx], or -1 if out of range. */
#include <psz_save.h>

s32 RoomGridCell_GetExit(RoomGridCell *cell, s32 dir_idx)
{
    if (dir_idx >= 0 && dir_idx < AREA_ROOM_EXIT_COUNT)
        return cell->exits[dir_idx];
    return AREA_ROOM_NONE;
}
