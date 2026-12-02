// FUN_02032d2c - readable. matched: src/arm9/FUN_02032d2c.c
/* Forward an attribute index query to AreaMapData when loaded, else return 0. */
#include <psz_scene.h>

int AreaManager_GetRoomAttr(AreaManagerState *mgr, int attr_idx)
{
    if (mgr->map_data)
        return AreaMapData_GetAttr(mgr->map_data, attr_idx);
    return 0;
}
