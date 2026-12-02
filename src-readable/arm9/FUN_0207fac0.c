// FUN_0207fac0 - readable. matched: src/arm9/FUN_0207fac0.c
/* Mark a StageTriggerObj as ready for activation. */
#include <psz_status.h>

void StageTrigger_MarkReady(StageTriggerObj *trigger)
{
    trigger->ready = 1;
}
