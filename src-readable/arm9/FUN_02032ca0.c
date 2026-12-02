// FUN_02032ca0 - readable. matched: src/arm9/FUN_02032ca0.c
/* Look up a 52-byte AreaRoomRecord from AreaMapData::room_table by room_idx. */
#include <psz_scene.h>

AreaRoomRecord *AreaManager_GetRoomRecord(AreaManagerState *mgr, int room_idx)
{
    AreaMapData *map_data = mgr->map_data;

    if (map_data) {
        AreaRoomRecord *rooms = map_data->room_table;
        if (rooms && room_idx >= 0 && room_idx < map_data->room_table_count)
            return &rooms[room_idx];
        return 0;
    }
    return 0;
}
