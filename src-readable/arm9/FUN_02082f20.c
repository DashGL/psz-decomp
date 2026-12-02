// FUN_02082f20 - readable. matched: src/arm9/FUN_02082f20.c
/* Look up the room kind bitmask (0..3) for a validated active room entry via local table copy. */
#include <psz_gameplay_v5.h>

u32 RoomMap_GetRoomKindMask(RoomMapLayout *layout, s32 room_idx)
{
    RoomMapEntry *rooms = layout->active_rooms;

    if (rooms && room_idx >= 0 && room_idx < layout->active_room_count) {
        s32 kind_idx = rooms[room_idx].rotation;

        if (kind_idx >= 0 && kind_idx < ROOM_KIND_COUNT) {
            RoomKindMaskTable mask_lut = g_RoomKindMaskTable;
            return mask_lut.masks[kind_idx];
        }
    }
    return 0;
}
