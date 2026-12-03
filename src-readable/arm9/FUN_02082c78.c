// FUN_02082c78 - readable. matched: src/arm9/FUN_02082c78.c
//
// Initializes a fixed 7-room linear stage layout with hardcoded exits, grid
// coordinates, room orientations, and random seeds, then finalizes with stage
// settings.

#include "psz_arm9_final_c.h"

void DungeonLayout_InitFixed7(FcFixedLayout *layout, int stage_variant)
{
    FcLayoutSettings copy, settings;

    layout->room_count = 7;
    layout->boss_room = 6;

    FC_RoomResetRecord(&layout->rooms[0]);
    layout->rooms[0].room_dir = 2;
    FC_RoomInitConfig(&layout->rooms[0], 8, stage_variant, 5, 0, 1);
    layout->rooms[0].exits[0] = 1;
    layout->rooms[0].grid_x = 3;
    layout->rooms[0].grid_y = 3;
    layout->rooms[0].seed = FC_DungeonRand(-1);

    FC_RoomResetRecord(&layout->rooms[1]);
    layout->rooms[1].room_dir = 0;
    FC_RoomInitConfig(&layout->rooms[1], 8, stage_variant, 0, 1, 1);
    layout->rooms[1].exits[2] = 0;
    layout->rooms[1].exits[0] = 2;
    layout->rooms[1].grid_x = 3;
    layout->rooms[1].grid_y = 2;
    layout->rooms[1].seed = FC_DungeonRand(-1);
    layout->rooms[1].cell_param = 2;

    FC_RoomResetRecord(&layout->rooms[2]);
    layout->rooms[2].room_dir = 1;
    FC_RoomInitConfig(&layout->rooms[2], 8, stage_variant, 1, 1, 1);
    layout->rooms[2].exits[2] = 1;
    layout->rooms[2].exits[1] = 3;
    layout->rooms[2].grid_x = 3;
    layout->rooms[2].grid_y = 1;
    layout->rooms[2].seed = FC_DungeonRand(-1);
    layout->rooms[2].cell_param = 2;

    FC_RoomResetRecord(&layout->rooms[3]);
    layout->rooms[3].room_dir = 1;
    FC_RoomInitConfig(&layout->rooms[3], 8, stage_variant, 0, 1, 1);
    layout->rooms[3].exits[3] = 2;
    layout->rooms[3].exits[1] = 4;
    layout->rooms[3].grid_x = 4;
    layout->rooms[3].grid_y = 1;
    layout->rooms[3].seed = FC_DungeonRand(-1);
    layout->rooms[3].cell_param = 3;

    FC_RoomResetRecord(&layout->rooms[4]);
    layout->rooms[4].room_dir = 2;
    FC_RoomInitConfig(&layout->rooms[4], 8, stage_variant, 1, 1, 1);
    layout->rooms[4].exits[3] = 3;
    layout->rooms[4].exits[2] = 5;
    layout->rooms[4].grid_x = 5;
    layout->rooms[4].grid_y = 1;
    layout->rooms[4].seed = FC_DungeonRand(-1);
    layout->rooms[4].cell_param = 3;

    FC_RoomResetRecord(&layout->rooms[5]);
    layout->rooms[5].room_dir = 2;
    FC_RoomInitConfig(&layout->rooms[5], 8, stage_variant, 0, 1, 1);
    layout->rooms[5].exits[0] = 4;
    layout->rooms[5].exits[2] = 6;
    layout->rooms[5].grid_x = 5;
    layout->rooms[5].grid_y = 2;
    layout->rooms[5].seed = FC_DungeonRand(-1);
    layout->rooms[5].cell_param = 0;

    FC_RoomResetRecord(&layout->rooms[6]);
    layout->rooms[6].room_dir = 2;
    FC_RoomInitConfig(&layout->rooms[6], 8, stage_variant, 6, 0, 1);
    layout->rooms[6].exits[0] = 5;
    layout->rooms[6].grid_x = 5;
    layout->rooms[6].grid_y = 3;
    layout->rooms[6].seed = FC_DungeonRand(-1);
    layout->rooms[6].cell_param = 0;

    FC_StageReadSettings(&settings, FC_StageGetCurrentId());
    copy = settings;
    FC_LayoutFinalize(layout, 7, &copy);
}
