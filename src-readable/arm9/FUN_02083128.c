// FUN_02083128 - readable. matched: src/arm9/FUN_02083128.c
/* Check whether the neighbor room linked at exit_slot from room_idx is marked visited. */
#include <psz_save.h>

s32 AreaMapData_IsNeighborVisited(AreaMapData *map_data, s32 room_idx, s32 exit_slot)
{
    AreaRoomEntry *room = AreaMapData_GetRoomEntry(map_data, room_idx);

    if (room) {
        s32 neighbor_idx;

        if (exit_slot >= 0 && exit_slot < AREA_ROOM_EXIT_COUNT)
            neighbor_idx = room->neighbor_slots[exit_slot];
        else
            neighbor_idx = AREA_ROOM_NONE;
        room = AreaMapData_GetRoomEntry(map_data, neighbor_idx);
        if (room) {
            if (room->flags & AREA_ROOM_FLAG_VISITED)
                return 1;
            return 0;
        }
    }
    return 0;
}
