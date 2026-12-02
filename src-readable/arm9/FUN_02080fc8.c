// FUN_02080fc8 - readable. matched: src/arm9/FUN_02080fc8.c
/* Tear down a StagePortalObj, releasing its extra buffer, child object, and bases. */
#include <psz_status.h>

StagePortalObj *StagePortal_Dtor(StagePortalObj *portal)
{
    void *child;

    portal->vtable = g_StagePortalVtable;
    portal->sub_vtable = g_StagePortalSubVtable;
    StagePortal_Cleanup(portal);
    if (portal->extra_buf) {
        psz_delete_buf(portal->extra_buf);
        portal->extra_buf = 0;
    }
    child = portal->child_obj;
    if (child) {
        StageObjChild_DeleteOwned(child);
        portal->child_obj = 0;
    }
    StagePortalSub_Dtor(&portal->sub_vtable);
    StageObjBase_Dtor(portal);
    return portal;
}
