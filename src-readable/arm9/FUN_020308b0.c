// FUN_020308b0 - readable. matched: src/arm9/FUN_020308b0.c
/* Set the trigger's selector byte when within [0, 2) and return the trigger pointer. */
#include <psz_stage_col.h>

StageObjTrigger *StageObjTrigger_SetSelector(StageObjTrigger *trigger, s32 sel)
{
    if (sel >= 0 && sel < STAGE_TRIGGER_SELECTOR_MAX)
        trigger->selector = sel;
    return trigger;
}
