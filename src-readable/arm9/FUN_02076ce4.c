// FUN_02076ce4 - readable. matched: src/arm9/FUN_02076ce4.c
/* Non-deleting destructor for a stage portal object and its embedded sub-object. */
#include <psz_action_ui.h>

StagePortalObj *StagePortalObj_Dtor(StagePortalObj *portal)
{
    StageSubObj_Dtor(portal->sub_obj);
    StageObjBase_Dtor(portal);
    return portal;
}
