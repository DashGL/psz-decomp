// FUN_02092b28 - readable. matched: src/arm9/FUN_02092b28.c
/* Allocate a 416-byte StageTriggerObj (variant B) and construct it with init_arg. */
#include <psz_msg_ui.h>

StageTriggerObj *StageTrigger_CreateB(void *init_arg)
{
    StageTriggerObj *trigger = psz_new(STAGE_TRIGGER_B_SIZE);

    if (trigger)
        trigger = StageTrigger_CtorB(trigger, init_arg);
    return trigger;
}
