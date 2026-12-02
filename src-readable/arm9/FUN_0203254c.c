// FUN_0203254c - readable. matched: src/arm9/FUN_0203254c.c
/* Destroy AreaManagerState's owned AreaMapData and clear g_AreaManager. */
#include <psz_scene.h>

extern AreaManagerState *g_AreaManager;

AreaManagerState *AreaManager_Dtor(AreaManagerState *mgr)
{
    AreaMapData *map_data = mgr->map_data;

    if (map_data) {
        if (map_data) {
            AreaMapData_Dtor(map_data);
            psz_delete(map_data);
        }
        mgr->map_data = 0;
    }
    g_AreaManager = 0;
    return mgr;
}
