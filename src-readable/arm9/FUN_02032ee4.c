// FUN_02032ee4 - readable. matched: src/arm9/FUN_02032ee4.c
/* Query the exit descriptor for the current block from AreaMapData. */
#include <psz_scene.h>

u32 AreaManager_QueryBlockExit(AreaManagerState *mgr, void *out_exit)
{
    AreaMapData *map_data = mgr->map_data;

    if (map_data)
        return AreaMapData_GetExit(map_data, mgr->curr_block_idx, out_exit);
    return 0;
}
