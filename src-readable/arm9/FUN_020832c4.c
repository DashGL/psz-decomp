// FUN_020832c4 - readable. matched: src/arm9/FUN_020832c4.c
/* Reset all fields, edge links, and neighbor arrays of a RoomGridCell to empty defaults. */
#include <psz_gameplay_v3.h>

void RoomGridCell_Reset(RoomGridCell *cell)
{
    s32 idx;
    cell->kind = 0;
    cell->room_id = AREA_ROOM_INDEX_NONE;
    cell->flag_02 = 0;
    cell->link_03 = AREA_ROOM_INDEX_NONE;
    cell->flag_04 = 0;
    cell->flag_05 = 0;
    cell->flag_06 = 0;
    cell->flag_07 = 0;
    cell->parent_id = AREA_ROOM_INDEX_NONE;
    cell->edge_a = AREA_ROOM_INDEX_NONE;
    cell->edge_b = AREA_ROOM_INDEX_NONE;
    cell->edge_c = AREA_ROOM_INDEX_NONE;
    cell->edge_d = AREA_ROOM_INDEX_NONE;
    cell->sub_a = AREA_ROOM_INDEX_NONE;
    cell->sub_b = AREA_ROOM_INDEX_NONE;
    for (idx = 0; idx < AREA_ROOM_LINK_SLOTS; idx++) {
        cell->neighbor_ids[idx] = AREA_ROOM_INDEX_NONE;
        cell->neighbor_flags[idx] = 0;
    }
}
