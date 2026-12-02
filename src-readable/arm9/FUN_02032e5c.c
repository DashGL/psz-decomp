// FUN_02032e5c - readable. matched: src/arm9/FUN_02032e5c.c
/* Bounds-checked lookup of an inline 52-byte AreaRoomRecord inside AreaMapData. */
#include <psz_scene.h>

AreaRoomRecord *AreaMapData_GetInlineRoom(AreaMapData *map_data, int room_idx)
{
    if (room_idx >= 0 && room_idx < map_data->room_count)
        return &map_data->rooms[room_idx];
    return 0;
}
