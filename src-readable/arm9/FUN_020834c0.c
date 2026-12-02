// FUN_020834c0 - readable. matched: src/arm9/FUN_020834c0.c
/* Look up the opposite room direction for indices 0..3 from the direction table, or return -1. */
#include <psz_gameplay_v3.h>

int RoomDir_GetOpposite(s32 dir_idx)
{
    RoomDirTable table = g_RoomDirTable;
    if (dir_idx >= 0 && dir_idx < ROOM_DIR_COUNT)
        return table.values[dir_idx];
    return AREA_ROOM_INDEX_NONE;
}
