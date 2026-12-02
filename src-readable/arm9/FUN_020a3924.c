// FUN_020a3924 - readable. matched: src/arm9/FUN_020a3924.c
/* Destroy the four relay switch trigger slots, portal sub-object, and stage base. */
#include <psz_ui_v2.h>

StageRelaySwitch *StageRelaySwitch_Dtor(StageRelaySwitch *relay_sw)
{
    StageObjChild_Dtor(&relay_sw->slot_aux);
    StageObjChild_Dtor(&relay_sw->slot_active);
    StageObjChild_Dtor(&relay_sw->slot_alt);
    StageObjChild_Dtor(&relay_sw->slot_primary);
    StagePortalSub_Dtor(relay_sw->portal_sub);
    StageObjBase_Dtor(relay_sw);
    return relay_sw;
}
