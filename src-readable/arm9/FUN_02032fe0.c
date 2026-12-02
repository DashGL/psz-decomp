// FUN_02032fe0 - readable. matched: src/arm9/FUN_02032fe0.c
/* Walk parent links from to_room toward from_room and return the exit direction index. */
#include <psz_scene.h>

int AreaManager_FindPathDirection(AreaManagerState *mgr, int mode_kind,
                                  int from_room, int to_room)
{
    AreaRoomRecord *start_room;
    AreaRoomRecord *cur_room;

    if (AreaMgr_IsCityBool(mgr))
        return -1;
    if (from_room == to_room)
        return -1;
    start_room = AreaManager_GetRoomRecord(mgr, from_room);
    cur_room = AreaManager_GetRoomRecord(mgr, to_room);
    if (!start_room || !cur_room)
        return -1;
    if (mode_kind == 1)
        return -1;
    while (cur_room) {
        int dir = cur_room->parent_dir;
        int next_room;

        if (dir >= 0 && dir < AREA_NEIGHBOR_COUNT)
            next_room = cur_room->neighbor_ids[dir];
        else
            next_room = -1;
        if (next_room == from_room)
            return AreaDir_Invert(cur_room->parent_dir);
        cur_room = AreaManager_GetRoomRecord(mgr, next_room);
    }
    return start_room->parent_dir;
}
