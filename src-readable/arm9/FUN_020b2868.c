// FUN_020b2868 - readable. matched: src/arm9/FUN_020b2868.c
/* Traverse the stage room graph via BFS up to depth 2 and record reachable unblocked rooms into the output list. */
#include <psz_ui_v7.h>

void MapRoomGraph_CollectNearby(void **graph_holder, void *out_list, MapRoomNode *start_room, s32 start_dir)
{
    u32 bfs_queue[21];

    MapBfsQueue_Init(bfs_queue);
    start_room->bfs_depth = 0;
    start_room->entry_dir = start_dir;
    MapBfsQueue_Push(bfs_queue, start_room);
    MapNearbyList_Reset(out_list);

    for (;;) {
        MapRoomNode *cur_room = MapBfsQueue_Pop(bfs_queue);
        s32 is_blocked;
        s8 cur_depth;
        s32 dir_idx;

        if (!cur_room)
            break;
        is_blocked = UIV7_FLAG_BOOL(cur_room->flags & MAP_BFS_BLOCKED_MASK);
        if (UIV7_IS_NONZERO(is_blocked))
            continue;
        cur_depth = cur_room->bfs_depth;
        if (cur_depth > 0 && cur_room->room_kind < 2)
            MapNearbyList_Add(out_list, cur_depth, cur_room->room_id);
        if (cur_room->bfs_depth >= MAP_BFS_MAX_DEPTH)
            continue;
        for (dir_idx = 0; dir_idx < MAP_BFS_DIR_COUNT; dir_idx++) {
            s32 adj_idx = cur_room->neighbors[dir_idx];
            if (adj_idx >= 0 && dir_idx != cur_room->entry_dir && !MapRoomNode_IsDoorBlocked(cur_room, dir_idx, 7)) {
                MapRoomNode *adj_room = MapRoomGraph_GetNode(*graph_holder, adj_idx);
                if (adj_room) {
                    adj_room->bfs_depth = UIV7_TO_S8(cur_depth + 1);
                    adj_room->entry_dir = MapDir_GetOpposite(dir_idx);
                    MapBfsQueue_Push(bfs_queue, adj_room);
                }
            }
        }
    }
}
