// FUN_020a3958 - readable. matched: src/arm9/FUN_020a3958.c
/* Destroy all relay switch members and bases, then free the relay switch allocation. */
#include <psz_ui_v2.h>

StageRelaySwitch *StageRelaySwitch_Delete(StageRelaySwitch *relay_sw)
{
    StageObjChild_Dtor(&relay_sw->slot_aux);
    StageObjChild_Dtor(&relay_sw->slot_active);
    StageObjChild_Dtor(&relay_sw->slot_alt);
    StageObjChild_Dtor(&relay_sw->slot_primary);
    StagePortalSub_Dtor(relay_sw->portal_sub);
    StageObjBase_Dtor(relay_sw);
    psz_delete(relay_sw);
    return relay_sw;
}
