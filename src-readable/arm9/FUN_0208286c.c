// FUN_0208286c - readable. matched: src/arm9/FUN_0208286c.c
/* Initialize an AreaRoomRecord's base header and reset all neighbor links, IDs, and flags. */
#include <psz_gameplay_v3.h>

void AreaRoomRecord_Reset(AreaRoomRecord *room)
{
    s32 idx;
    Gp3_AreaRoomBaseInit(room);
    room->room_flags = 0;
    for (idx = 0; idx < AREA_ROOM_LINK_SLOTS; idx++) {
        room->neighbor_ids[idx] = AREA_ROOM_INDEX_NONE;
        room->neighbor_flags[idx] = 0;
    }
    room->parent_room = AREA_ROOM_INDEX_NONE;
    room->next_room = AREA_ROOM_INDEX_NONE;
    for (idx = 0; idx < AREA_ROOM_SUB_SLOTS; idx++)
        room->sub_ids[idx] = AREA_ROOM_INDEX_NONE;
    room->flag_2c = 0;
    room->flag_2d = 0;
    room->link_a = AREA_ROOM_INDEX_NONE;
    room->link_b = AREA_ROOM_INDEX_NONE;
    room->link_c = AREA_ROOM_INDEX_NONE;
    room->flag_33 = 0;
    room->flag_31 = 0;
    room->link_d = AREA_ROOM_INDEX_NONE;
}
