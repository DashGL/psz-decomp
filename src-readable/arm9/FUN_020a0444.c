// FUN_020a0444 - readable. matched: src/arm9/FUN_020a0444.c
/* Destroy the embedded barrier collider trigger and stage base without freeing memory. */
#include <psz_ui_v2.h>

StageBarrierTrigger *StageBarrierTrigger_Dtor(StageBarrierTrigger *barrier)
{
    ColliderTrigger_Dtor(barrier->collider_trigger);
    StageObjBase_Dtor(barrier);
    return barrier;
}
