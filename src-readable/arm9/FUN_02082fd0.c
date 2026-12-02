// FUN_02082fd0 - readable. matched: src/arm9/FUN_02082fd0.c
/* Resolve a rotated room warp portal's destination world position and facing angle. */
#include <psz_gameplay_v5.h>

s32 RoomMap_GetWarpTarget(void *room_map, VecFx32 *out_pos, s16 *out_angle, s32 room_idx, s32 dir_code)
{
    s32 portal_idx = RoomMap_DirToIndex(dir_code);
    RoomMapEntry *room_entry;

    if (portal_idx < 0 || portal_idx >= ROOM_KIND_COUNT)
        return 0;
    room_entry = RoomMap_GetEntryByIdx(room_map, room_idx);
    if (!room_entry)
        return 0;
    portal_idx = (portal_idx + (ROOM_KIND_COUNT - room_entry->rotation)) % ROOM_KIND_COUNT;
    if (g_StageWarpMgr) {
        RoomWarpPortals *portals = StageWarpMgr_GetPortals(g_StageWarpMgr);

        if (portals) {
            s32 *exit_pt = portals->exit_pts[portal_idx];
            s32 *entry_pt = portals->entry_pts[portal_idx];

            if (exit_pt && entry_pt) {
                VecFx32 dest_pos;

                dest_pos.x = exit_pt[0];
                dest_pos.y = 0;
                dest_pos.z = exit_pt[1];
                *out_pos = dest_pos;
                *out_angle = Math_Atan2Fx(exit_pt[0] - entry_pt[0], exit_pt[1] - entry_pt[1]);
                return 1;
            }
        }
    }
    return 0;
}
