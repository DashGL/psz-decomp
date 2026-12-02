// FUN_02032c5c - readable. matched: src/arm9/FUN_02032c5c.c
/* Query the spawn position and rotation of the active portal in the current block. */
#include <psz_scene.h>

int AreaManager_QueryPortalPos(AreaManagerState *mgr, void *out_pos, void *out_rot)
{
    AreaMapData *map_data = mgr->map_data;

    if (map_data && mgr->active_portal_idx >= 0)
        return AreaMapData_GetPortalPos(map_data, out_pos, out_rot,
                                        mgr->curr_block_idx, mgr->active_portal_idx);
    return 0;
}
