// FUN_020b2bf4 - readable. matched: src/arm9/FUN_020b2bf4.c
/* Iterate generated map rooms and randomly mark eligible non-selected room exits with optional gate flag 4. */
#include <psz_ui_v6.h>

void MapGenCtrl_MarkOptionalGates(MapGenCtrl *ctrl, MapGenSource *source)
{
    u32 gate_chance = 0;
    s32 raw_chance = ctrl->settings->gate_chance;
    u32 room_count;
    u32 room_idx;

    if (raw_chance >= 0 && raw_chance <= 100)
        gate_chance = raw_chance;
    room_count = source->room_count;
    for (room_idx = 0; room_idx < room_count; room_idx++) {
        MapGenRoomNode *room = UiV6_MapGenGetSourceRoom(source, room_idx);
        if (room && !UIV6_ENUM_BIT(room->room_flags, MAPGEN_ROOM_FLAG_SPECIAL) &&
            !UIV6_ENUM_BIT(room->room_flags, MAPGEN_ROOM_FLAG_LOCKED) &&
            UiV6_MapGenRandBounded(MAPGEN_BRANCH_ROLL_MAX) < gate_chance) {
            s32 dir_idx;
            s32 selected_dir = room->selected_dir;
            for (dir_idx = 0; dir_idx < MAPGEN_LINK_DIR_COUNT; dir_idx++) {
                if (UiV6_MapGenNextLinkedRoom(room, dir_idx) >= 0 &&
                    !UiV6_MapGenHasLinkMask(room, dir_idx, MAPGEN_GATE_LINK_MASK) &&
                    selected_dir != dir_idx)
                    UiV6_MapGenSetLinkType(room, dir_idx, MAPGEN_GATE_LINK_FLAG);
            }
        }
    }
}
