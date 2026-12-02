// FUN_020835c0 - readable. matched: src/arm9/FUN_020835c0.c
/* Build a room-ID-indexed lookup map from up to 19 entries in a RoomCandidateList. */
#include <psz_gameplay_v3.h>

RoomCandidateMap *RoomCandidateMap_BuildFromList(RoomCandidateMap *map, RoomCandidateList *list)
{
    s32 clear_idx;
    u32 limit;
    u32 scan_idx;
    for (clear_idx = 0; clear_idx < ROOM_CAND_LIST_CAP; clear_idx++)
        map->by_room[clear_idx] = 0;
    limit = list->count;
    if (limit >= ROOM_CAND_LIST_CAP)
        limit = ROOM_CAND_COPY_MAX;
    for (scan_idx = 0; scan_idx < limit; scan_idx++) {
        RoomGridCell *cell = Gp3_RoomCandidateGet(list, scan_idx);
        if (cell && cell->room_id >= 0 && cell->room_id < ROOM_CAND_LIST_CAP)
            map->by_room[cell->room_id] = cell;
    }
    return map;
}
