// FUN_02076cf8 - readable. matched: src/arm9/FUN_02076cf8.c
/* Deleting destructor for a stage portal object and its embedded sub-object. */
#include <psz_action_ui.h>

StagePortalObj *StagePortalObj_Delete(StagePortalObj *portal)
{
    StageSubObj_Dtor(portal->sub_obj);
    StageObjBase_Dtor(portal);
    psz_delete(portal);
    return portal;
}
