// FUN_0209fb84 - readable. matched: src/arm9/FUN_0209fb84.c
/* Deleting destructor for WorldFxPortalObj; cleans up children, base, and frees self. */
#include <psz_world_fx.h>

WorldFxPortalObj *WorldFxPortal_DeletingDtor(WorldFxPortalObj *portal)
{
    portal->vtable = g_WorldFxPortalVtable;
    if (WORLDFX_FLAG_ENUM_TEST(g_WorldAreaMgr->area_flags, WORLD_AREA_FLAG_CLEANUP))
        WorldFxPortal_Deactivate(portal);
    StageObjChild_Dtor(&portal->trigger_3);
    StageObjChild_Dtor(&portal->trigger_2);
    StageObjChild_Dtor(&portal->trigger_1);
    StageObjChild_Dtor(&portal->trigger_0);
    StageObjBase_Dtor(portal);
    psz_delete(portal);
    return portal;
}
