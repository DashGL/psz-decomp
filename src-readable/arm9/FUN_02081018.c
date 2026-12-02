// FUN_02081018 - readable. matched: src/arm9/FUN_02081018.c
/* Destroy a stage portal object's buffers, subobject, embedded base, and free the portal itself. */
#include <psz_gameplay_v5.h>

StagePortalObj *StagePortalObj_DeletingDtor(StagePortalObj *portal)
{
    void *sub_obj;

    portal->vtable = g_StagePortalVtable;
    portal->sub_vtable = g_StagePortalSubVtable;
    StagePortal_Cleanup(portal);
    if (portal->owned_buf) {
        psz_free_buf(portal->owned_buf);
        portal->owned_buf = 0;
    }
    sub_obj = portal->sub_res_obj;
    GP5_DELETE_SUB_PTR(sub_obj, portal->sub_res_obj, FieldSubObj_Dtor);
    StagePortalSub_Dtor(&portal->sub_vtable);
    FieldObj_DestroyBase(portal);
    psz_delete(portal);
    return portal;
}
