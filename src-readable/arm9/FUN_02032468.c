// FUN_02032468 - readable. matched: src/arm9/FUN_02032468.c
/* Initialize StageFog and allocate/construct the global AreaManager singleton. */
#include <psz_scene.h>

extern AreaManagerState *g_AreaManager;

void AreaManager_Create(void)
{
    AreaManagerState *mgr;

    StageFog_Create();
    mgr = psz_new(AREA_MANAGER_BYTES);
    if (mgr)
        mgr = AreaManager_Ctor(mgr);
    g_AreaManager = mgr;
}
