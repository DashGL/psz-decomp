// FUN_020a19e4 - readable. matched: src/arm9/FUN_020a19e4.c
/* Destroy the portal switch members and stage base, then free the switch allocation. */
#include <psz_ui_v2.h>

StagePortalSwitch *StagePortalSwitch_Delete(StagePortalSwitch *portal_sw)
{
    StageObjChild_Dtor(&portal_sw->trigger_b);
    StageObjChild_Dtor(&portal_sw->trigger_a);
    StageSubObj_Dtor(portal_sw->sub_obj);
    StageObjBase_Dtor(portal_sw);
    psz_delete(portal_sw);
    return portal_sw;
}
