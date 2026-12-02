// FUN_02092a38 - readable. matched: src/arm9/FUN_02092a38.c
/* Set state flag bit 0 on a StageTriggerObj when its state is not locked. */
#include <psz_msg_ui.h>

void StageTrigger_SetFlagA(StageTriggerObj *trigger)
{
    if (trigger->state != UI_TRIGGER_STATE_LOCKED)
        trigger->state_flags |= UI_TRIGGER_FLAG_A;
}
