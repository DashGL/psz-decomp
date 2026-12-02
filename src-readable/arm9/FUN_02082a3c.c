// FUN_02082a3c - readable. matched: src/arm9/FUN_02082a3c.c
/* Clear the area map room array pointer and count, invalidate current room ID, and return self. */
#include <psz_gameplay_v2.h>

AreaGenMapState *AreaMapData_Reset(AreaGenMapState *map_data)
{
    map_data->room_array = 0;
    map_data->room_count = 0;
    map_data->current_room_id = AREA_MAP_ROOM_NONE;
    return map_data;
}
