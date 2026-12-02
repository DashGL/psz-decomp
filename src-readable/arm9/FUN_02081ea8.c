// FUN_02081ea8 - readable. matched: src/arm9/FUN_02081ea8.c
/* Roll target room and branch counts from settings, build the dungeon graph, and select the exit. */
#include <psz_gameplay_v5.h>

void RoomGen_GenerateLayout(RoomGenState *gen, RoomGenSettings *settings)
{
    s32 branch_quota;

    if (settings->min_rooms >= 2 && settings->min_rooms <= settings->max_rooms &&
        settings->max_rooms < ROOMGEN_MAX_ROOMS) {
        s32 room_extra = 0;
        s32 room_span = settings->max_rooms - settings->min_rooms;

        if (room_span)
            room_extra = RoomGen_RandRange(room_span);
        gen->target_rooms = settings->min_rooms + room_extra;
    } else
        gen->target_rooms = ROOMGEN_DEFAULT_ROOMS;
    branch_quota = 0;
    if (settings->min_branches >= 0 && settings->min_branches <= settings->max_branches &&
        settings->max_branches < ROOMGEN_MAX_BRANCHES) {
        s32 branch_extra = 0;
        s32 branch_span = settings->max_branches - settings->min_branches;

        if (branch_span)
            branch_extra = RoomGen_RandRange(branch_span);
        branch_quota = settings->min_branches + branch_extra;
    }
    RoomGen_InitQuotas(gen, gen->target_rooms, branch_quota);
    RoomGen_InitStartRoom(gen, settings->start_mode);
    RoomGen_FinalizeGraph(gen);
    if (gen->placed_rooms < gen->target_rooms) {
        RoomGen_ExpandBranch(gen);
        RoomGen_FinalizeGraph(gen);
    }
    RoomGen_SelectBossRoom(gen, settings->shuffle_exit);
}
