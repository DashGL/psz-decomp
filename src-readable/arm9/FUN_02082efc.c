// FUN_02082efc - readable. matched: src/arm9/FUN_02082efc.c
/* Copy a fixed-table area room record into the destination buffer, or clear it when out of range. */
#include <psz_gameplay_v3.h>

void AreaMapData_CopyFixedRoom(AreaRoomRecord *dst, AreaMapData *map_data, s32 room_idx)
{
    if (room_idx >= 0 && room_idx < map_data->fixed_room_count) {
        Gp3_AreaRoomCopy(dst, &map_data->fixed_rooms[room_idx]);
        return;
    }
    Gp3_AreaRoomClearEmpty(dst);
}
