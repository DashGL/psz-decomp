// FUN_02082be4 - readable. matched: src/arm9/FUN_02082be4.c
/* Initialize the primary area room entry and, in boss-pair mode, append a second room entry. */
#include <psz_gameplay_v2.h>

void AreaGen_InitRoomList(AreaGenMapState *map_state, const s32 *key_input, s32 gen_mode)
{
    map_state->active_index = AREA_MAP_ROOM_NONE;
    Gp2_AreaGenResetRoom(&map_state->rooms[0]);
    map_state->rooms[0].flags = 0;
    map_state->rooms[0].key_words[0] = key_input[0];
    map_state->rooms[0].key_words[1] = key_input[1];
    map_state->rooms[0].key_words[2] = key_input[2];
    map_state->rooms[0].key_words[3] = key_input[3];
    map_state->rooms[0].key_words[4] = key_input[4];
    map_state->rooms[0].room_kind = AREA_GEN_ROOM_KIND_START;
    map_state->rooms[0].room_sub = AREA_GEN_ROOM_SUB_STD;
    map_state->rooms[0].seed_val = Gp2_AreaGenRandBounded(AREA_MAP_ROOM_NONE);
    if (gen_mode == AREA_GEN_MODE_BOSS_PAIR) {
        Gp2_AreaGenResetRoom(&map_state->rooms[1]);
        map_state->rooms[1].flags = 0;
        Gp2_AreaKeyBuildPreset(&map_state->rooms[1], gen_mode, key_input[0], AREA_MAP_ROOM_NONE);
        map_state->rooms[1].room_kind = AREA_GEN_ROOM_KIND_BOSS;
        map_state->rooms[1].room_sub = AREA_GEN_ROOM_SUB_STD;
        map_state->rooms[1].room_mode = gen_mode;
        map_state->rooms[1].seed_val = Gp2_AreaGenRandBounded(AREA_MAP_ROOM_NONE);
        map_state->generated_count = 2;
    } else
        map_state->generated_count = 1;
}
