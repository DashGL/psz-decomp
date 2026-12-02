// FUN_0209399c - readable. matched: src/arm9/FUN_0209399c.c
/* Return 1 when a StageTriggerObj timer has reached its mode-dependent expiration threshold. */
#include <psz_msg_ui.h>

int StageTrigger_IsTimerExpired(StageTriggerObj *trigger)
{
    s32 threshold = trigger->timer_limit;
    s32 elapsed = trigger->timer_value;

    if (elapsed < threshold && trigger->mode_flag)
        return 1;
    if (UI_TRIGGER_TIMER_LIMIT - elapsed * trigger->rate_scale < threshold && !trigger->mode_flag)
        return 1;
    return 0;
}
