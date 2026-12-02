// FUN_0208c0fc - readable. matched: src/arm9/FUN_0208c0fc.c
/* Destroy a StagePortal's child component, embedded sub-object, and base without freeing storage. */
#include <psz_net.h>

StagePortal *StagePortal_Dtor(StagePortal *portal)
{
    StageObjChild_Dtor(portal->child_obj);
    StageSubObj_Dtor(&portal->sub_vtable);
    StageObjBase_Dtor(portal);
    return portal;
}
