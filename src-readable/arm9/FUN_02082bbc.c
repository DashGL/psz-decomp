// FUN_02082bbc - readable. matched: src/arm9/FUN_02082bbc.c
/* Build a default area room seed and initialize the area map's room list from it. */
#include <psz_gameplay_v3.h>

void AreaMapData_InitDefaultRooms(AreaMapData *map_data, u32 area_id, u32 seed_param)
{
    AreaRoomSeed seed;
    Gp3_AreaRoomSeedInit(&seed, area_id, AREA_GEN_DEFAULT_KIND, AREA_GEN_DEFAULT_ROWS,
                         AREA_GEN_DEFAULT_SEED_FLAG, seed_param);
    Gp3_AreaGenInitRoomList(map_data, &seed, AREA_ROOM_INDEX_NONE);
}
