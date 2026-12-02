// FUN_02032c80 - readable. matched: src/arm9/FUN_02032c80.c
/* Query the world bounding box of the current block from AreaMapData. */
#include <psz_scene.h>

int AreaManager_QueryBlockBounds(AreaManagerState *mgr, void *out_min, void *out_max)
{
    AreaMapData *map_data = mgr->map_data;

    if (map_data && AreaMapData_GetBounds(map_data, out_min, out_max, mgr->curr_block_idx))
        return 1;
    return 0;
}
