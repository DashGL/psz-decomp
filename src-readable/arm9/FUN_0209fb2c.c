// FUN_0209fb2c - readable. matched: src/arm9/FUN_0209fb2c.c
/* Non-deleting destructor for WorldFxPortalObj; deactivates if area cleanup flag is set. */
#include <psz_world_fx.h>

WorldFxPortalObj *WorldFxPortal_Dtor(WorldFxPortalObj *portal)
{
    portal->vtable = g_WorldFxPortalVtable;
    if (WORLDFX_FLAG_ENUM(g_WorldAreaMgr->area_flags, WORLD_AREA_FLAG_CLEANUP))
        WorldFxPortal_Deactivate(portal);
    StageObjChild_Dtor(&portal->trigger_3);
    StageObjChild_Dtor(&portal->trigger_2);
    StageObjChild_Dtor(&portal->trigger_1);
    StageObjChild_Dtor(&portal->trigger_0);
    StageObjBase_Dtor(portal);
    return portal;
}
