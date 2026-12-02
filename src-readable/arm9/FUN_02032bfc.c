// FUN_02032bfc - readable. matched: src/arm9/FUN_02032bfc.c
/* Resolve the destination AreaKey for portal_idx, or initialize out_key empty if no map. */
#include <psz_scene.h>

void AreaManager_GetPortalKey(AreaKey *out_key, AreaManagerState *mgr, int portal_idx)
{
    if (mgr->map_data)
        AreaMapData_GetPortalKey(out_key, mgr->map_data, portal_idx);
    else
        AreaKey_Ctor(out_key);
}
