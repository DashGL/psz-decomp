// FUN_020b257c - readable. matched: src/arm9/FUN_020b257c.c
/* Advance a map-generator walker slot to its next unvisited linked room and update the room budget. */
#include <psz_ui_v6.h>

s32 MapGenWalker_StepBranchSlot(MapGenWalker *walker, s32 slot_idx, void *map_ctx)
{
    MapGenRoomNode *room;

    if (slot_idx < 0 || slot_idx >= MAPGEN_WALKER_SLOT_LIMIT)
        return 0;
    room = UiV6_MapGenGetRoomNode(map_ctx, UiV6_MapGenGetSlotRoom(walker, slot_idx));
    if (room) {
        s32 next_room;
        room->room_flags |= MAPGEN_ROOM_FLAG_VISITED;
        next_room = UiV6_MapGenNextLinkedRoom(room, room->selected_dir);
        if (next_room >= 0) {
            s32 seen = 0;
            s32 scan_idx;

            for (scan_idx = 0; scan_idx < walker->active_slots; scan_idx++) {
                if (next_room == walker->slot_rooms[scan_idx]) {
                    seen = 1;
                    break;
                }
            }
            room = UiV6_MapGenGetRoomNode(map_ctx, next_room);
            if (room) {
                if (seen)
                    walker->slot_rooms[slot_idx] = -1;
                else if (UIV6_ENUM_BIT(room->room_flags, MAPGEN_ROOM_FLAG_VISITED))
                    walker->slot_rooms[slot_idx] = -1;
                else
                    walker->slot_rooms[slot_idx] = next_room;
                if (!UIV6_ENUM_BIT(room->room_flags, MAPGEN_ROOM_FLAG_SPECIAL) && walker->remaining_rooms > 0)
                    walker->remaining_rooms--;
                return 1;
            }
        }
    }
    walker->slot_rooms[slot_idx] = -1;
    return 0;
}
