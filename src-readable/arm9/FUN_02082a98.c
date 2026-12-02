// FUN_02082a98 - readable. matched: src/arm9/FUN_02082a98.c
/* Allocate a temporary dungeon generator, build a room graph from stage settings, and export the map. */
#include <psz_gameplay_v5.h>

void RoomMap_BuildFromSettings(RoomMapLayout *layout, s32 *gen_input)
{
    RoomGenSettings settings_copy;
    RoomGenSettings settings_raw;
    s32 room_idx;
    RoomGenState *gen = psz_new(ROOMGEN_OBJ_SIZE);

    if (gen)
        gen = RoomGen_Ctor(gen);
    if (gen) {
        StageCtrl_GetRoomSettings(&settings_raw, StageCtrl_GetInstance());
        settings_copy = settings_raw;
        RoomGen_GenerateLayout(gen, &settings_copy);
        RoomGen_ApplyBossOverride(gen, &settings_copy, gen_input[0]);
        for (room_idx = 0; room_idx < ROOMGEN_MAX_ROOMS; room_idx++)
            RoomMapEntry_Init(&layout->entries[room_idx]);
        layout->room_count = gen->placed_rooms;
        layout->build_status = RoomGen_ConvertToMap(gen, layout, layout->room_count, gen_input);
    }
    GP5_DELETE_LOCAL(gen, RoomGen_Dtor);
}
