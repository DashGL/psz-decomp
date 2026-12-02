// FUN_02032960 - readable. matched: src/arm9/FUN_02032960.c
/* Invalidate active_portal_idx and clear the generated room layout in AreaMapData. */
#include <psz_scene.h>

void AreaManager_ClearMapLayout(AreaManagerState *mgr)
{
    mgr->active_portal_idx = AREA_ID_INVALID;
    if (mgr->map_data)
        AreaMapData_Clear(mgr->map_data);
}
