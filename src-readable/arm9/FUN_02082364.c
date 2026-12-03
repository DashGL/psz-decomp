// FUN_02082364 - readable. matched: src/arm9/FUN_02082364.c
//
// Populates dungeon room records from generated grid cells, assigning preset
// or candidate room configs, exit links/flags, randomized encounter orders,
// and multiplayer special-room overrides.

#include "psz_arm9_final_c.h"

int DungeonGen_BuildRooms(FcDungeonGen *gen, FcDungeonRec *records, int count, int *settings)
{
    int selected = -1;
    int kind = -1;
    u32 total = gen->cell_count;
    u32 cell_idx;
    int room_idx;
    u32 sub_cnt;
    int order[2], exit_idx, swap_tmp;
    u32 ord_idx, rand_idx;
    FcDungeonCell *cell;
    FcDungeonRec *entry;
    FcRoomCandList *candidates = 0;
    FcRoomHead previous;

    for (cell_idx = 0; cell_idx < total; cell_idx++) {
        cell = FC_GridGetCell(gen->grid_ctx, cell_idx);
        if (!cell)
            continue;
        room_idx = cell->room_index;
        if (room_idx < 0 || count <= room_idx)
            return -1;
        entry = &records[room_idx];
        if (!FC_RoomResolveKind(gen, &kind, &entry->room_dir, cell))
            return -1;
        entry->preset_id = cell->preset_id;
        if (entry->preset_id != -1) {
            FC_RoomInitPreset(entry, entry->preset_id, settings[0], settings[1]);
            if (FC_AS_U8(FC_AS_S8(entry->preset_id - 6)) <= 1)
                entry->room_flags |= 2;
        } else {
            candidates = FC_RoomGetCandidates(kind);
            if (!candidates->count)
                return -1;
            rand_idx = FC_RoomPickCandidate(gen, records, count, candidates, cell, kind);
            FC_RoomInitConfig(entry, settings[0], settings[1], kind,
                              candidates->pairs[2 * rand_idx], candidates->pairs[2 * rand_idx + 1]);
        }
        for (exit_idx = 0; exit_idx < 4; exit_idx++) {
            entry->exits[exit_idx] = cell->exits[exit_idx];
            if (FC_CellHasExitFlag(cell, exit_idx, 1))
                FC_RoomSetExitFlag(entry, exit_idx, 1);
            if (FC_CellHasExitFlag(cell, exit_idx, 2))
                FC_RoomSetExitFlag(entry, exit_idx, 2);
            if (FC_CellHasExitFlag(cell, exit_idx, 4))
                FC_RoomSetExitFlag(entry, exit_idx, 4);
        }
        sub_cnt = cell->sub_count;
        if (sub_cnt > 2)
            sub_cnt = 2;
        if (sub_cnt) {
            for (ord_idx = 0; ord_idx < 2; ord_idx++)
                order[ord_idx] = FC_AS_S8(ord_idx);
            for (ord_idx = 0; ord_idx < 2; ord_idx++) {
                rand_idx = FC_DungeonRand(2);
                swap_tmp = order[rand_idx];
                order[rand_idx] = order[ord_idx];
                order[ord_idx] = swap_tmp;
            }
            for (ord_idx = 0; ord_idx < sub_cnt; ord_idx++)
                entry->order[ord_idx] = order[ord_idx];
        }
        entry->sub_count = cell->sub_count;
        entry->special_count = cell->special_count;
        entry->grid_x = cell->grid_x - gen->origin_x;
        entry->grid_y = cell->grid_y - gen->origin_y;
        entry->seed = FC_DungeonRand(-1);
        entry->extra_tag = cell->extra_tag;
        entry->zone_id = FC_DungeonMapZone(gen, cell->zone_key);
        entry->cell_param = cell->cell_param;
        switch (kind) {
        case 5:
            break;
        case 6:
            selected = room_idx;
            break;
        }
    }
    if ((FC_SessionIsOnline(FC_FieldSessionState) || FC_SessionIsLocalMulti(FC_FieldSessionState)) &&
        FC_WifiCheckFlagA(0) && selected >= 0 && selected < count) {
        entry = &records[selected];
        previous.a = entry->head.a;
        previous.b = entry->head.b;
        previous.c = entry->head.c;
        FC_VOL_STORE_INT(previous.d, entry->head.d);
        FC_VOL_STORE_INT(previous.e, entry->head.e);
        if (previous.c == 6) {
            FC_RoomInitConfig(entry, previous.a, previous.b, 4, 0, 1);
            selected = -1;
        }
    }
    return selected;
}
