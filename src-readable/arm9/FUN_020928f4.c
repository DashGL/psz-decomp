// FUN_020928f4 - readable. matched: src/arm9/FUN_020928f4.c
/* Test flag bit 0 (selector 0) or bit 1 (selector 1) on a StageTriggerObj state_flags word. */
#include <psz_msg_ui.h>

int StageTrigger_TestStateFlag(StageTriggerObj *trigger, int flag_selector)
{
    if (flag_selector == 0) {
        if (trigger->state_flags & UI_TRIGGER_FLAG_A)
            return 1;
    } else if (flag_selector == 1) {
        if (trigger->state_flags & UI_TRIGGER_FLAG_B)
            return 1;
    }
    return 0;
}
