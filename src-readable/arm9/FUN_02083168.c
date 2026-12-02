// FUN_02083168 - readable. matched: src/arm9/FUN_02083168.c
/* Mark the room at room_idx as visited when room_idx falls within map_data bounds. */
#include <psz_save.h>

void AreaMapData_MarkRoomVisited(AreaMapData *map_data, s32 room_idx)
{
    AreaRoomEntry *room_list = map_data->rooms;
    AreaRoomEntry *target;

    if (room_list && room_idx >= 0 && room_idx < map_data->room_count)
        target = &room_list[room_idx];
    else
        target = 0;
    if (target)
        target->flags |= AREA_ROOM_FLAG_VISITED;
}
