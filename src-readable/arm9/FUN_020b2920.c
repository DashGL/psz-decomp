// FUN_020b2920 - readable. matched: src/arm9/FUN_020b2920.c
/* Pick random rooms from the tier pool up to count times, incrementing exit usage and shifting chains. */
#include <psz_ui_v3.h>

void RoomGen_ExpandRandomRooms(RoomGeneratorObj *gen, void *tier_pool, u32 expand_count)
{
    u32 step_idx;

    for (step_idx = 0; step_idx < expand_count; step_idx++) {
        s32 room_idx = RoomTierBuckets_PickRandom(tier_pool);

        if (room_idx >= 0) {
            RoomGenRoom *room = RoomTable_Get(gen->room_table, room_idx);

            if (room && room->exit_count < ROOM_GEN_MAX_EXITS) {
                room->exit_count++;
                if (room->exit_count >= ROOM_GEN_MAX_EXITS)
                    RoomTierSet_RemoveRoom(tier_pool, room_idx);
                RoomGen_ShiftChainCoords(gen, room, 0, 1);
            }
        }
    }
}
