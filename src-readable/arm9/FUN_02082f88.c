// FUN_02082f88 - readable. matched: src/arm9/FUN_02082f88.c
/* Return a room's neighbor index for the given direction slot, or -1 if invalid. */
#include <psz_gameplay_v3.h>

int AreaMapData_GetNeighborId(AreaMapData *map_data, s32 room_idx, s32 dir_slot)
{
    AreaRoomRecord *room = AreaMapData_GetRoomPtr(map_data, room_idx);
    if (room && dir_slot >= 0 && dir_slot < AREA_ROOM_LINK_SLOTS)
        return room->neighbor_ids[dir_slot];
    return AREA_ROOM_INDEX_NONE;
}
