// FUN_02083068 - readable. matched: src/arm9/FUN_02083068.c
/* Find the first unblocked cardinal exit edge for room_idx and output its 3D position and facing angle. */
#define G8_USE_ARM_ATAN2
#include "psz_game_v8.h"

int RoomLayout_FindOpenExit(void *layout, VecFx32 *out_pos, u16 *out_angle, int room_idx)
{
    G8RoomLayoutEntry *room_entry = G8RoomLayout_GetEntry(layout, room_idx);
    s32 **edge_tbl;
    s32 *edge_a, *edge_b;
    int dir_idx, rot_dir, is_blocked;
    VecFx32 exit_pos;
    if (room_entry && g_G8RoomEdgeMgr) {
        edge_tbl = G8RoomEdgeMgr_GetEdges(g_G8RoomEdgeMgr);
        if (edge_tbl) {
            for (dir_idx = 0; dir_idx < G8_ROOM_DIR_COUNT; dir_idx++) {
                edge_a = G8_VOL_EDGE_PTR(edge_tbl, dir_idx);
                edge_b = edge_tbl[dir_idx + G8_ROOM_DIR_COUNT];
                if (!edge_a || !edge_b)
                    continue;
                if (dir_idx >= 0 && dir_idx < G8_ROOM_DIR_COUNT &&
                    room_entry->rotation >= 0 && room_entry->rotation < G8_ROOM_DIR_COUNT)
                    rot_dir = (room_entry->rotation + dir_idx) % G8_ROOM_DIR_COUNT;
                else
                    rot_dir = -1;
                if (rot_dir >= 0 && rot_dir < G8_ROOM_DIR_COUNT)
                    is_blocked = (room_entry->dir_flags[rot_dir] & G8_ROOM_EDGE_BLOCKED_MASK) != 0;
                else
                    is_blocked = 0;
                if (!is_blocked) {
                    exit_pos.x = edge_a[0];
                    exit_pos.y = 0;
                    exit_pos.z = edge_a[1];
                    *out_pos = exit_pos;
                    *out_angle = G8Math_Atan2(edge_a[0] - edge_b[0], edge_a[1] - edge_b[1]);
                    return 1;
                }
            }
        }
    }
    return 0;
}
