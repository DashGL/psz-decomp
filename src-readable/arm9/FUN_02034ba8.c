// FUN_02034ba8 - readable. matched: src/arm9/FUN_02034ba8.c
/* Register the global scene collision manager and construct its land holder and collider manager. */
#include <psz_stage_v4.h>

SceneCollisionMgrV4 *SceneColMgr_Ctor(SceneCollisionMgrV4 *mgr)
{
    void *child;
    mgr->land_holder = 0;
    mgr->collider_mgr = 0;
    g_SceneColMgrV4 = mgr;
    child = psz_new(STAGE_LAND_HOLDER_SIZE);
    if (child)
        child = LandModelHolder_CtorV4(child);
    mgr->land_holder = child;
    child = psz_new(STAGE_COLLIDER_MGR_SIZE);
    if (child)
        child = ColliderMgr_CtorV4(child);
    mgr->collider_mgr = child;
    return mgr;
}
