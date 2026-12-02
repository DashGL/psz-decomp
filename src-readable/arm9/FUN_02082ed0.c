// FUN_02082ed0 - readable. matched: src/arm9/FUN_02082ed0.c
/* Copy a dynamic area room record into the destination buffer, or clear it when out of range. */
#include <psz_gameplay_v3.h>

void AreaMapData_CopyRoom(AreaRoomRecord *dst, AreaMapData *map_data, s32 room_idx)
{
    AreaRoomRecord *rooms = map_data->rooms;
    if (rooms && room_idx >= 0 && room_idx < map_data->room_count)
        Gp3_AreaRoomCopy(dst, &rooms[room_idx]);
    else
        Gp3_AreaRoomClearEmpty(dst);
}
