// FUN_02032488 - readable. matched: src/arm9/FUN_02032488.c
/* Tear down the global AreaManager singleton and destroy StageFog. */
#include <psz_scene.h>

extern AreaManagerState *g_AreaManager;

void AreaManager_Destroy(void)
{
    AreaManagerState *mgr = g_AreaManager;

    if (mgr) {
        if (mgr) {
            AreaManager_Dtor(mgr);
            psz_delete(mgr);
        }
        g_AreaManager = 0;
    }
    StageFog_Destroy();
}
