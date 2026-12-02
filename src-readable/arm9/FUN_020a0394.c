// FUN_020a0394 - readable. matched: src/arm9/FUN_020a0394.c
/* Allocate and construct a stage barrier trigger object from its spawn descriptor. */
#include <psz_ui_v2.h>

void *StageBarrierTrigger_Create(void *spawn_desc)
{
    void *barrier = psz_new(STAGE_BARRIER_TRIG_BYTES);

    if (barrier)
        barrier = StageBarrierTrigger_Ctor(barrier, spawn_desc);
    return barrier;
}
