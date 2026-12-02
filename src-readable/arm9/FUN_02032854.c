// FUN_02032854 - readable. matched: src/arm9/FUN_02032854.c
/* Query the directional marker bitmask for the AreaManager's current block index. */
#include <psz_scene.h>

u32 AreaManager_GetBlockMarker(AreaManagerState *mgr)
{
    if (mgr->map_data)
        return AreaMapData_GetMarker(mgr->map_data, mgr->curr_block_idx);
    return 0;
}
