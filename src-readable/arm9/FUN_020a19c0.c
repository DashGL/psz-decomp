// FUN_020a19c0 - readable. matched: src/arm9/FUN_020a19c0.c
/* Destroy the portal switch trigger slots, sub-object, and stage base in reverse order. */
#include <psz_ui_v2.h>

StagePortalSwitch *StagePortalSwitch_Dtor(StagePortalSwitch *portal_sw)
{
    StageObjChild_Dtor(&portal_sw->trigger_b);
    StageObjChild_Dtor(&portal_sw->trigger_a);
    StageSubObj_Dtor(portal_sw->sub_obj);
    StageObjBase_Dtor(portal_sw);
    return portal_sw;
}
