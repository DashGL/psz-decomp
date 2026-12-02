// FUN_02076d20 - readable. matched: src/arm9/FUN_02076d20.c
/* Poll the field signal manager and latch the triggered state once its descriptor signal fires. */
#include <psz_gameplay_v4.h>

void FieldTriggerObj_PollSignal(FieldTriggerObj *trigger)
{
    if (!trigger->triggered) {
        FieldTriggerDesc *desc = trigger->desc;
        if (Gp4_QueryFieldSignal(g_FieldSignalMgr, FIELD_TRIGGER_SIGNAL_KIND, desc->signal_id))
            trigger->triggered = 1;
    }
}
