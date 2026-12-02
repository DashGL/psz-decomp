// FUN_020926b8 - readable. matched: src/arm9/FUN_020926b8.c
/* Allocate a 324-byte StageTriggerObj (variant A) and construct it with init_arg. */
#include <psz_msg_ui.h>

StageTriggerObj *StageTrigger_CreateA(void *init_arg)
{
    StageTriggerObj *trigger = psz_new(STAGE_TRIGGER_A_SIZE);

    if (trigger)
        trigger = StageTrigger_CtorA(trigger, init_arg);
    return trigger;
}
