// FUN_0208c118 - readable. matched: src/arm9/FUN_0208c118.c
/* Destroy a StagePortal's child component, embedded sub-object, and base, then free its storage. */
#include <psz_net.h>

StagePortal *StagePortal_Delete(StagePortal *portal)
{
    StageObjChild_Dtor(portal->child_obj);
    StageSubObj_Dtor(&portal->sub_vtable);
    StageObjBase_Dtor(portal);
    psz_delete(portal);
    return portal;
}
