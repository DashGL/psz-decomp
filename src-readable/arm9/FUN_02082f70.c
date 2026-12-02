// FUN_02082f70 - readable. matched: src/arm9/FUN_02082f70.c
/* Return 1 when room_id is non-negative and matches the area map's current room ID, else 0. */
#include <psz_gameplay_v2.h>

int AreaMapData_IsActiveRoom(AreaGenMapState *map_data, s32 room_id)
{
    if (room_id >= 0 && room_id == map_data->current_room_id)
        return 1;
    return 0;
}
