// FUN_020b2c94 - readable. matched: src/arm9/FUN_020b2c94.c
/* Walk a contiguous 52-byte room record array and randomly set optional gate flag 4 on eligible exits. */
#include <psz_ui_v6.h>

void MapGenRecord_MarkRandomGates(MapGenRoomRecord *records, u32 room_count, MapGenSettings *settings)
{
    u32 room_idx;
    s32 gate_chance = 0;

    if (settings->gate_chance >= 0 && settings->gate_chance <= 100)
        gate_chance = settings->gate_chance;
    for (room_idx = 0; room_idx < room_count; room_idx++) {
        MapGenRoomRecord *rec = &records[room_idx];
        if (rec->room_kind != MAPGEN_REC_SKIP_KIND_A && rec->room_kind != MAPGEN_REC_SKIP_KIND_B &&
            UiV6_MapGenRandBounded(MAPGEN_BRANCH_ROLL_MAX) < UIV6_TO_U32(gate_chance)) {
            s32 selected_dir = rec->selected_dir;
            s32 dir_idx;
            for (dir_idx = 0; dir_idx < MAPGEN_LINK_DIR_COUNT; dir_idx++) {
                s32 link_key = UIV6_ROOM_LINK_KEY(rec, dir_idx);
                if (link_key >= 0) {
                    s32 has_flag = UIV6_ROOM_LINK_FLAG(rec, dir_idx);
                    if (!has_flag && selected_dir != dir_idx && dir_idx >= 0 && dir_idx < MAPGEN_LINK_DIR_COUNT)
                        rec->link_flags[dir_idx] |= MAPGEN_GATE_LINK_FLAG;
                }
            }
        }
    }
}
