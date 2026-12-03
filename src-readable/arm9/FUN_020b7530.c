// FUN_020b7530 - readable. matched: src/arm9/FUN_020b7530.c
/* Record the current room ID and passable neighbor exits (direction + door flags) into path_log. */
#include "psz_upper_v7.h"

void MapPathLog_RecordCurrentRoom(UpperMapPathLog *path_log)
{
    UpperRoomDesc room_desc;
    UpperRoomDirs dir_copy, dir_angles;
    UpperRoomNode *cur_room;
    s32 dir_idx = 0;
    s8 exit_cnt = 0;

    room_desc.words[0] = g_MapController->room_desc_words[0];
    room_desc.words[1] = g_MapController->room_desc_words[1];
    room_desc.words[2] = g_MapController->room_desc_words[2];
    room_desc.words[3] = g_MapController->room_desc_words[3];
    room_desc.words[4] = g_MapController->room_desc_words[4];
    if (Map_ValidateRoomDesc(&room_desc))
        path_log->status = 0;
    else {
        path_log->status = 1;
        return;
    }
    cur_room = Map_GetRoomById(g_MapController, g_MapController->current_room_id);
    if (!cur_room || UPPER7_BIT0_SET(cur_room->flags))
        return;
    path_log->entries[path_log->entry_count].room_id = g_MapController->current_room_id;
    exit_cnt = 0;
    dir_idx = 0;
    dir_angles = g_MapDirAngles;
    for (; dir_idx < UPPER_MAP_DIR_COUNT; dir_idx++) {
        if (UPPER7_NONNEG_SELECT(MapRoom_GetNeighborId(cur_room, dir_idx))) {
            UpperRoomNode *nbr_room;
            dir_copy = dir_angles;
            nbr_room = Map_GetRoomById(g_MapController, MapRoom_GetNeighborId(cur_room, dir_idx));
            if (nbr_room && !UPPER7_BIT0_SET(nbr_room->flags)) {
                path_log->entries[path_log->entry_count].exit_dirs[exit_cnt] = dir_copy.angles[dir_idx];
                if (Map_CheckRoomExitFlag(cur_room, dir_idx, 1))
                    path_log->entries[path_log->entry_count].door_flags[exit_cnt] = 1;
                else if (Map_CheckRoomExitFlag(cur_room, dir_idx, 2))
                    path_log->entries[path_log->entry_count].door_flags[exit_cnt] = 2;
                else if (Map_CheckRoomExitFlag(cur_room, dir_idx, 4))
                    path_log->entries[path_log->entry_count].door_flags[exit_cnt] = 4;
                exit_cnt++;
            }
        }
    }
    path_log->entries[path_log->entry_count].exit_count = exit_cnt;
    path_log->entry_count++;
}
