// FUN_02082fac - readable. matched: src/arm9/FUN_02082fac.c
/* Return a pointer to a dynamic room record by index, or null when out of bounds. */
#include <psz_gameplay_v3.h>

AreaRoomRecord *AreaMapData_GetRoomPtr(AreaMapData *map_data, s32 room_idx)
{
    AreaRoomRecord *rooms = map_data->rooms;
    if (rooms && room_idx >= 0 && room_idx < map_data->room_count)
        return &rooms[room_idx];
    return 0;
}
