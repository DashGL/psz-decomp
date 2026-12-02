// FUN_02082a30 - readable. matched: src/arm9/FUN_02082a30.c
/* Clear the area map data room array pointer and return self. */
#include <psz_gameplay_v2.h>

AreaGenMapState *AreaMapData_ClearRoomPtr(AreaGenMapState *map_data)
{
    map_data->room_array = 0;
    return map_data;
}
