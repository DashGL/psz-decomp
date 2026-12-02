// FUN_020a0458 - readable. matched: src/arm9/FUN_020a0458.c
/* Destroy the embedded barrier collider trigger and stage base, then free the object. */
#include <psz_ui_v2.h>

StageBarrierTrigger *StageBarrierTrigger_Delete(StageBarrierTrigger *barrier)
{
    ColliderTrigger_Dtor(barrier->collider_trigger);
    StageObjBase_Dtor(barrier);
    psz_delete(barrier);
    return barrier;
}
